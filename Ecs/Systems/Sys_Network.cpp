#include "Sys_Network.hpp"

namespace ecs::system {

    void Network::initClient(network::IClientPtr client) {
        _client = std::move(client);
        _isServer = false;

        _client->onReceive([this](const network::Packet& packet) {
            auto bytes = packet.serialize();
            _receivedNetworkQueue.push(bytes);

            dispatchPacket(packet);
        });
    }

    void Network::initServer(network::IServerPtr server) {
        _server = std::move(server);
        _isServer = true;

        _server->onReceive([this](network::ClientId clientId, const network::Packet& packet) {
            auto bytes = packet.serialize();
            _receivedNetworkQueue.push(bytes);
            dispatchPacket(packet);
        });

        _server->onConnect([this](network::ClientId clientId) {
            network::Packet response(network::PacketType::CONNECT_ACK);
            response.setClientId(clientId);
            auto bytes = response.serialize();
            _newConnectionResponseQueue.push(bytes);
        });
    }

    void Network::tick_run(Registry& registry) {
        if (_isServer && _server) {
            _server->poll();
        } else if (_client) {
            _client->poll();
        }

        processOutgoingPackets();
    }

    void Network::dispatchPacket(const network::Packet& packet) {
        auto bytes = packet.serialize();

        switch (packet.getType()) {
            case network::PacketType::ENTITY_SPAWN:
                _newEntityQueue.push(bytes);
                break;

            case network::PacketType::PLAYER_POSITION:
            case network::PacketType::ENTITY_POSITION:
                _updatePositionQueue.push(bytes);
                break;

            case network::PacketType::ENTITY_DESTROY:
            case network::PacketType::PLAYER_DEATH:
                _killEntityQueue.push(bytes);
                break;

            case network::PacketType::CONNECT_ACK:
                _newConnectionResponseQueue.push(bytes);
                break;

            case network::PacketType::ENTITY_HEALTH:
                _updateEntityHealthQueue.push(bytes);
                break;

            case network::PacketType::SCORE_UPDATE:
                _updateEntityScoreQueue.push(bytes);
                break;

            case network::PacketType::GAME_END:
                _endGameQueue.push(bytes);
                break;

            case network::PacketType::GAME_START:
                _newLevelQueue.push(bytes);
                break;

            default:
                break;
        }
    }

    void Network::processOutgoingPackets() {
        while (!_toSendNetworkQueue.empty()) {
            auto& bytes = _toSendNetworkQueue.front();

            try {
                network::Packet packet = network::Packet::deserialize(bytes);

                if (_isServer && _server) {
                    _server->broadcast(packet);
                } else if (_client) {
                    _client->send(packet);
                }
            } catch (...) {
            }

            _toSendNetworkQueue.pop();
        }
    }

    void Network::queueSend(const network::Packet& packet) {
        auto bytes = packet.serialize();
        _toSendNetworkQueue.push(bytes);
    }

    void Network::queueBroadcast(const network::Packet& packet) {
        if (_isServer && _server) {
            _server->broadcast(packet);
        }
    }
}
