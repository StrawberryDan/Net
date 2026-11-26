#pragma once


#include <cstdint>
#include <string>
#include <variant>
#include <vector>


#include "Strawberry/Core/Markers.hpp"
#include "Strawberry/Core/Types/Result.hpp"
#include "nlohmann/json.hpp"


namespace Strawberry::Net::Websocket
{
    class Message
    {
    public:
        enum class Opcode;
        using Payload = std::vector<uint8_t>;

        public:
            explicit Message(Opcode opcode, Payload payload = {});
            explicit Message(const std::string& string);
            explicit Message(const nlohmann::json& json);
            explicit Message(std::vector<uint8_t> bytes);


        [[nodiscard]] Opcode GetOpcode() const
        {
            return mOpcode;
        }


        [[nodiscard]] std::vector<uint8_t> AsBytes() const
        {
            return mPayload;
        }


        [[nodiscard]] std::string                               AsString() const;
        [[nodiscard]] Core::Result<nlohmann::json, std::string> AsJSON() const;
        [[nodiscard]] uint16_t                                  GetCloseStatusCode() const;


        void Append(const Message& other);

    private:
        Opcode  mOpcode;
        Payload mPayload;
    };


    enum class Message::Opcode
    {
        Continuation,
        Text,
        Binary,
        Close,
        Ping,
        Pong,
    };

	inline auto format_as(Message::Opcode x) noexcept
	{
		switch (x)
		{
		case Message::Opcode::Continuation: return "Continuation";
		case Message::Opcode::Text: return "Text";
		case Message::Opcode::Binary: return "Binary";
		case Message::Opcode::Close: return "Close";
		case Message::Opcode::Ping: return "Ping";
		case Message::Opcode::Pong: return "Pong";
		default: Core::Unreachable();
		}
	}
} // namespace Strawberry::Net::Websocket
