module;
#include "gateway.pb.h"
export module push.messages:gateway.CreateDeliveryRequestEncoder;
import :MessageEncoder;
import :UuidEncoder;
import :gateway.CreateDeliveryRequest;

namespace push::messages::gateway {
export struct CreateDeliveryRequestEncoder : public MessageEncoder {
    CreateDeliveryRequestEncoder() = delete;

    [[nodiscard]]
    static Buffer encode(const CreateDeliveryRequest &value) {
        schema::CreateDeliveryRequest request;

        UuidEncoder::encode(request.mutable_notification_id(), value.messageId);
        switch (value.status) {
            case CreateDeliveryRequest::DeliveryStatus::Error:
                request.set_status(
                    schema::CreateDeliveryRequest_DeliveryStatus::CreateDeliveryRequest_DeliveryStatus_ERROR
                );
                break;
            case CreateDeliveryRequest::DeliveryStatus::Success:
                request.set_status(
                    schema::CreateDeliveryRequest_DeliveryStatus::CreateDeliveryRequest_DeliveryStatus_SUCCESS
                );
                break;
        }
        return serialize(request);
    }
};
}