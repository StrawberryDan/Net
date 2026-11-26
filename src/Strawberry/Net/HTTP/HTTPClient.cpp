#include "Strawberry/Net/HTTP/HTTPClient.hpp"


namespace Strawberry::Net::HTTP
{
    HTTPClient::HTTPClient(const Endpoint& endpoint)
        : HTTPClientBase<Socket::TCPSocket>(endpoint)
	{
		Core::Logging::Info("Opening HTTP Client on {}", endpoint.ToString());
	}


    HTTPSClient::HTTPSClient(const Endpoint& endpoint)
        : HTTPClientBase<Socket::TLSSocket>(endpoint)
	{
		Core::Logging::Info("Opening HTTP/S Client on {}", endpoint.ToString());
	}
} // namespace Strawberry::Net::HTTP
