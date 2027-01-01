module;
#include "gateway.pb.h"
export module push.messages:gateway.CreateDeliveryRequest;

import push.common;

namespace push::messages::gateway {
export struct CreateDeliveryRequest {
    enum class DeliveryStatus {
        Error = schema::CreateDeliveryRequest_DeliveryStatus::CreateDeliveryRequest_DeliveryStatus_ERROR,
        Success = schema::CreateDeliveryRequest_DeliveryStatus::CreateDeliveryRequest_DeliveryStatus_SUCCESS,
    };

    Uuid messageId;
    DeliveryStatus status;

    CreateDeliveryRequest(
        const Uuid &messageId,
        const DeliveryStatus status
    ) :
        messageId(messageId),
        status(status) {
    }
};
}