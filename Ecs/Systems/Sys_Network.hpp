#ifndef SYS_NETWORK_HPP
#define SYS_NETWORK_HPP

#include "../ISystem.hpp"
#include "../../Network/Interface/IClient.hpp"
#include "../../Network/Interface/IServer.hpp"
#include "../../Network/Protocol/Packet.hpp"
#include <queue>
#include <vector>
#include <cstdint>

namespace ecs::system {

    using byte = uint8_t;

    class Network : public ISystem {
    public:
        void initClient(network::IClientPtr client);
        void initServer(network::IServerPtr server);

        void tick_run(Registry& registry) override;

        std::queue<std::vector<byte>>& getReceivedQueue() { return _receivedNetworkQueue; }
        std::queue<std::vector<byte>>& getNewEntityQueue() { return _newEntityQueue; }
        std::queue<std::vector<byte>>& getUpdatePositionQueue() { return _updatePositionQueue; }
        std::queue<std::vector<byte>>& getKillEntityQueue() { return _killEntityQueue; }
        std::queue<std::vector<byte>>& getNewConnectionResponseQueue() { return _newConnectionResponseQueue; }
        std::queue<std::vector<byte>>& getUpdateEntityHealthQueue() { return _updateEntityHealthQueue; }
        std::queue<std::vector<byte>>& getUpdateEntityScoreQueue() { return _updateEntityScoreQueue; }
        std::queue<std::vector<byte>>& getEndGameQueue() { return _endGameQueue; }
        std::queue<std::vector<byte>>& getNewLevelQueue() { return _newLevelQueue; }

        std::queue<std::vector<byte>>& getToSendQueue() { return _toSendNetworkQueue; }

        void queueSend(const network::Packet& packet);
        void queueBroadcast(const network::Packet& packet);

    private:
        void processIncomingPackets();
        void processOutgoingPackets();
        void dispatchPacket(const network::Packet& packet);

        network::IClientPtr _client;
        network::IServerPtr _server;
        bool _isServer = false;

        std::queue<std::vector<byte>> _receivedNetworkQueue;
        std::queue<std::vector<byte>> _toSendNetworkQueue;
        std::queue<std::vector<byte>> _newEntityQueue;
        std::queue<std::vector<byte>> _updatePositionQueue;
        std::queue<std::vector<byte>> _killEntityQueue;
        std::queue<std::vector<byte>> _newConnectionResponseQueue;
        std::queue<std::vector<byte>> _updateEntityHealthQueue;
        std::queue<std::vector<byte>> _updateEntityScoreQueue;
        std::queue<std::vector<byte>> _endGameQueue;
        std::queue<std::vector<byte>> _newLevelQueue;
    };
}

#endif