namespace Network{
    class INetwork
    {
        public:
            virtual ~INetwork() = default;
            virtual void send() = 0;
            virtual void receive() = 0;
            virtual void setEndpoint() = 0;
            virtual void getEndpoint() = 0;
    };
}