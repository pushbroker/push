export module push.broker:upstream.PeerConnection;
import :crypto.Base64;
import :crypto.KeyAgreement;
import :crypto.aes.Aes256;
import :storage.Storage;
import :upstream.HandshakeException;
import :upstream.HubClient;
import :upstream.Peer;

import push.messages;

namespace push {
using messages::hub::HubClientCreateSessionLinkRequest;
using messages::hub::HubServerCreateSessionLinkResponse;
using messages::session::SessionClientCreateSessionLinkRequest;
using messages::session::SessionClientCreateSessionLinkRequestEncoder;
using messages::session::SessionServerCreateSessionLinkErrorResponse;
using messages::session::SessionServerCreateSessionLinkResponse;
using messages::session::SessionServerCreateSessionLinkResponseEncoder;
using messages::session::SessionServerCreateSessionLinkSuccessResponse;

namespace broker {
using crypto::Base64;
using crypto::CryptoException;
using crypto::KeyAgreement;
using crypto::aes::Aes256;
using storage::Storage;

namespace upstream {
struct PeerConnection {
  private:
    static constexpr auto ResponseTimeout = std::chrono::seconds(10);
    static constexpr auto ResponsePollingInterval = std::chrono::milliseconds(10);

  public:
    HubClient hubClient;
    Aes256 cipher;

    PeerConnection(
        const Peer &peer,
        const std::shared_ptr<Storage> &storage,
        const std::shared_ptr<AppConfig> &appConfig
    ) :
        hubClient(peer.address, peer.wsPort),
        cipher(performHandshake(peer, hubClient, storage, appConfig)) {
    }

    PeerConnection(const PeerConnection &other) = default;

    PeerConnection(PeerConnection &&other) noexcept = default;

    PeerConnection &operator=(const PeerConnection &other) = default;

    PeerConnection &operator=(PeerConnection &&other) noexcept = default;

    virtual ~PeerConnection() {
        hubClient.close();
    }

  private:
    static Aes256 performHandshake(
        const Peer &peer,
        const HubClient &hubClient,
        const std::shared_ptr<Storage> &storage,
        const std::shared_ptr<AppConfig> &appConfig
    ) {
        std::future<Aes256> initConnectionSessionFuture =
            std::async(std::launch::async, [&peer, &hubClient, &storage, &appConfig] -> Aes256 {
                return performHandshake(peer.publicKey, hubClient, storage, appConfig);
            });
        if (initConnectionSessionFuture.wait_for(ResponseTimeout) == std::future_status::ready) {
            return initConnectionSessionFuture.get();
        }
        throw HandshakeException(HandshakeException::Reason::Timeout);
    }

    static Aes256 performHandshake(
        const X25519PublicKey &peerKey,
        const HubClient &hubClient,
        const std::shared_ptr<Storage> &storage,
        const std::shared_ptr<AppConfig> &appConfig
    ) {
        const X25519KeyPair ephemeralKeyPair(X25519KeyPair::generate());
        const Aes256 ephemeralCipher(calculateCipher(ephemeralKeyPair.getPrivateKey(), peerKey));
        Aes256 peerCipher(calculateCipher(storage->getPrivateKey(), peerKey));
        const SessionClientCreateSessionLinkRequest clusterCreateSessionLinkRequest(
            storage->getSessionId(), storage->getUnitsStorage()->getApplications(), appConfig->getApplicationVersion()
        );
        hubClient.send(
            std::make_shared<HubClientCreateSessionLinkRequest>(
                Uuid::generateV7(),
                PublicKey(ephemeralKeyPair.getPublicKey().getContent()),
                ephemeralCipher.encrypt(
                    SessionClientCreateSessionLinkRequestEncoder::encode(clusterCreateSessionLinkRequest)
                )
            )
        );
        std::shared_ptr<HubServerCreateSessionLinkResponse> createSessionLinkResponse(nullptr);
        do {
            std::shared_ptr<HubServerMessage> hubServerMessage(nullptr);
            if (hubClient.tryReceive(hubServerMessage))
                createSessionLinkResponse =
                    std::dynamic_pointer_cast<HubServerCreateSessionLinkResponse>(hubServerMessage);
            std::this_thread::sleep_for(ResponsePollingInterval);
        } while (createSessionLinkResponse == nullptr);
        bool isEncryptedByPeerKey(true);
        Buffer responseData;
        try {
            responseData = peerCipher.decrypt(createSessionLinkResponse->cryptogram);
        } catch (const CryptoException &) {
            isEncryptedByPeerKey = false;
            responseData = ephemeralCipher.decrypt(createSessionLinkResponse->cryptogram);
        }
        const std::shared_ptr<SessionServerCreateSessionLinkResponse> clusterResponse(
            SessionServerCreateSessionLinkResponseEncoder::decode(responseData)
        );
        if (isEncryptedByPeerKey) {
            if (processSuccessResponse(clusterResponse, storage))
                return peerCipher;
        } else {
            processFailedResponse(clusterResponse);
        }
        throw HandshakeException(HandshakeException::Reason::InvalidResponse);
    }

    [[nodiscard]]
    static bool processSuccessResponse(
        const std::shared_ptr<SessionServerCreateSessionLinkResponse> &response,
        const std::shared_ptr<Storage> &storage
    ) {
        if (const std::shared_ptr<SessionServerCreateSessionLinkSuccessResponse> successResponse(
                std::dynamic_pointer_cast<SessionServerCreateSessionLinkSuccessResponse>(response)
            );
            successResponse != nullptr) {
            const Buffer apiToken(Base64::encode(successResponse->apiToken));
            storage->setApiToken(apiToken.asStringView());
            return true;
        }
        return false;
    }

    static void processFailedResponse(const std::shared_ptr<SessionServerCreateSessionLinkResponse> &response) {
        if (const std::shared_ptr<SessionServerCreateSessionLinkErrorResponse> errorResponse(
                std::dynamic_pointer_cast<SessionServerCreateSessionLinkErrorResponse>(response)
            );
            errorResponse != nullptr) {
            switch (errorResponse->code) {
                case SessionServerCreateSessionLinkErrorResponse::Code::TryAgain:
                    throw HandshakeException(HandshakeException::Reason::TryAgain);
                case SessionServerCreateSessionLinkErrorResponse::Code::InvalidSession:
                    throw HandshakeException(HandshakeException::Reason::InvalidSession);
                default:
                    throw HandshakeException(HandshakeException::Reason::InvalidErrorCode);
            }
        }
    }

    static Aes256 calculateCipher(
        X25519PrivateKey hostKey,
        const X25519PublicKey &peerKey
    ) {
        const KeyAgreement keyAgreement(std::move(hostKey));
        const Aes256Key key(keyAgreement.calculate(peerKey));
        return Aes256(key);
    }
};
}
}
}