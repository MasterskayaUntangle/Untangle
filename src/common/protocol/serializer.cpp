#include "common/protocol/serializer.h"

#include <cmath>
#include <cstddef>
#include <exception>
#include <optional>
#include <string_view>
#include <utility>
#include <variant>

#include "common/protocol/messages_json.hpp"

namespace common::protocol {
namespace {

using Json = nlohmann::json;

/// Visit only the active DTO. The frame codec writes the type separately.
Json packetBody(const AnyPacket& packet) {
    return std::visit(
        [](const auto& message) -> Json {
            return message;
        },
        packet);
}

/// Check numeric fields before the generated adapters can narrow them to uint32_t.
void checkNumbers(const Json& object, bool snapshot) {
    for (const auto& [key, value] : object.items()) {
        if (snapshot && key == "elapsed_seconds") {
            if (!value.is_number() || !std::isfinite(value.get<double>())) {
                throw SerializationError("Invalid elapsed_seconds");
            }
        } else if (value.is_number()) {
            (void)detail::readUint32(value);
        }
    }
}

/// Match the header against the alternatives of AnyPacket, stopping at the first match.
template <std::size_t... Is>
[[nodiscard]] AnyPacket parseByPacketType(PacketType type, const Json& body, std::index_sequence<Is...>) {
    std::optional<AnyPacket> result;
    const bool matched = ([&]() {
        using Message = std::variant_alternative_t<Is, AnyPacket>;
        if (Message::kType != type) {
            return false;
        }
        auto message = body.get<Message>();
        // Macro-generated adapters ignore extra keys. A MoveNode must not pass as SelectNode.
        if (Json(message) != body) {
            throw SerializationError("Payload does not match the packet schema");
        }
        result.emplace(std::move(message));
        return true;
    }() || ...);

    if (!matched) {
        throw SerializationError("Unsupported PacketType: " + std::to_string(static_cast<unsigned>(type)));
    }
    return std::move(result.value());
}

}  // namespace

/// Serialize only the message body to CBOR.
/// CBOR encoding follows RFC 8949.
/// @throws SerializationError if the active DTO cannot be encoded.
std::vector<std::uint8_t> CborSerializer::serialize(const AnyPacket& packet) {
    try {
        return Json::to_cbor(packetBody(packet));
    } catch (const std::exception& e) {
        throw SerializationError("CBOR serialization failed: " + std::string(e.what()));
    }
}

/// Decode one complete CBOR map using the type supplied by the frame header.
/// @throws SerializationError for unknown types, malformed CBOR or incompatible fields.
AnyPacket CborSerializer::deserialize(PacketType type, std::span<const std::uint8_t> payload) {
    try {
        const auto body = Json::from_cbor(payload);
        if (!body.is_object()) {
            throw SerializationError("Expected a CBOR map as the packet body");
        }
        checkNumbers(body, type == GameStateSnapshotMsg::kType);
        using namespace std::literals;
        for (std::string_view key : {"rooms"sv, "cursors"sv}) {
            const auto entries = body.find(key);
            if (entries != body.end() && entries->is_array()) {
                for (const auto& entry : *entries) {
                    if (!entry.is_object()) {
                        throw SerializationError("Expected a DTO map");
                    }
                    checkNumbers(entry, false);
                }
            }
        }
        return parseByPacketType(type, body, std::make_index_sequence<std::variant_size_v<AnyPacket>>{});
    } catch (const SerializationError&) {
        throw;
    } catch (const std::exception& e) {
        throw SerializationError("CBOR deserialization failed: " + std::string(e.what()));
    }
}

/// Return readable JSON for a valid packet or a diagnostic for invalid input.
std::string CborSerializer::toDebugJsonString(PacketType type, std::span<const std::uint8_t> payload) {
    try {
        return packetBody(deserialize(type, payload)).dump(4);
    } catch (const std::exception& e) {
        return std::string("Invalid CBOR data: ") + e.what();
    }
}

}  // namespace common::protocol
