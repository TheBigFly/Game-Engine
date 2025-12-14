#ifndef PACKET_READER_HPP
#define PACKET_READER_HPP

#include "Packet.hpp"
#include "PacketType.hpp"
#include "PayloadTypes.hpp"

namespace network {

    class PacketReader {
    public:
        static payload::Connect readConnect(Packet& packet) {
            payload::Connect data;
            packet >> data;
            return data;
        }

        static payload::ConnectAck readConnectAck(Packet& packet) {
            payload::ConnectAck data;
            packet >> data;
            return data;
        }

        static payload::Disconnect readDisconnect(Packet& packet) {
            payload::Disconnect data;
            packet >> data;
            return data;
        }

        static payload::PlayerInput readPlayerInput(Packet& packet) {
            payload::PlayerInput data;
            packet >> data;
            return data;
        }

        static payload::PlayerPosition readPlayerPosition(Packet& packet) {
            payload::PlayerPosition data;
            packet >> data;
            return data;
        }

        static payload::PlayerShoot readPlayerShoot(Packet& packet) {
            payload::PlayerShoot data;
            packet >> data;
            return data;
        }

        static payload::PlayerDeath readPlayerDeath(Packet& packet) {
            payload::PlayerDeath data;
            packet >> data;
            return data;
        }

        static payload::PlayerRespawn readPlayerRespawn(Packet& packet) {
            payload::PlayerRespawn data;
            packet >> data;
            return data;
        }

        static payload::EntitySpawn readEntitySpawn(Packet& packet) {
            payload::EntitySpawn data;
            packet >> data;
            return data;
        }

        static payload::EntityDestroy readEntityDestroy(Packet& packet) {
            payload::EntityDestroy data;
            packet >> data;
            return data;
        }

        static payload::EntityPosition readEntityPosition(Packet& packet) {
            payload::EntityPosition data;
            packet >> data;
            return data;
        }

        static payload::EntityHealth readEntityHealth(Packet& packet) {
            payload::EntityHealth data;
            packet >> data;
            return data;
        }

        static payload::ScoreUpdate readScoreUpdate(Packet& packet) {
            payload::ScoreUpdate data;
            packet >> data;
            return data;
        }

        static payload::LevelChange readLevelChange(Packet& packet) {
            payload::LevelChange data;
            packet >> data;
            return data;
        }

        static payload::GameEnd readGameEnd(Packet& packet) {
            payload::GameEnd data;
            packet >> data;
            return data;
        }

        static payload::Ping readPing(Packet& packet) {
            payload::Ping data;
            packet >> data;
            return data;
        }

        static payload::Pong readPong(Packet& packet) {
            payload::Pong data;
            packet >> data;
            return data;
        }
    };

}

#endif
