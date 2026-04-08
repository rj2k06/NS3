#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/flow-monitor-module.h"
#include <vector>
#include <iostream>

using namespace ns3;

class ChatServerApp : public Application {
public:
    ChatServerApp () : m_socket (0), m_port (9000), m_useTcp (false) {}
    void Setup (uint16_t port, bool useTcp) { 
        m_port = port; 
        m_useTcp = useTcp;
    }

private:
    virtual void StartApplication (void) {
        TypeId tid = m_useTcp ? TcpSocketFactory::GetTypeId () : UdpSocketFactory::GetTypeId ();
        m_socket = Socket::CreateSocket (GetNode (), tid);
        m_socket->Bind (InetSocketAddress (Ipv4Address::GetAny (), m_port));
        
        if (m_useTcp) {
            m_socket->Listen ();
            m_socket->SetAcceptCallback (
                MakeNullCallback<bool, Ptr<Socket>, const Address &> (),
                MakeCallback (&ChatServerApp::HandleAccept, this));
        } else {
            m_socket->SetRecvCallback (MakeCallback (&ChatServerApp::HandleRead, this));
        }
    }

    void HandleAccept (Ptr<Socket> socket, const Address& from) {
        socket->SetRecvCallback (MakeCallback (&ChatServerApp::HandleRead, this));
    }

    void HandleRead (Ptr<Socket> socket) {
        Ptr<Packet> packet;
        Address from;
        while ((packet = socket->RecvFrom (from))) {
            uint32_t size = packet->GetSize();
            double timestamp = Simulator::Now().GetSeconds();

            std::stringstream msg;
            msg << "ACK | Received at: " << timestamp << "s | Size: " << size << " bytes";
            std::string responseString = msg.str();
            
            std::cout << "Server [Processing]: Message from " << InetSocketAddress::ConvertFrom(from).GetIpv4() << std::endl;
            
            Ptr<Packet> responsePkt = Create<Packet> ((uint8_t*)responseString.c_str (), responseString.length ());
            socket->SendTo (responsePkt, 0, from);
        }
    }

    Ptr<Socket> m_socket;
    uint16_t m_port;
    bool m_useTcp;
};

class ChatClientApp : public Application {
public:
    ChatClientApp () : m_socket (0) {}
    void Setup (Address address, Time interval, std::string clientName, bool useTcp) {
        m_peer = address;
        m_interval = interval;
        m_name = clientName;
        m_useTcp = useTcp;
    }

private:
    virtual void StartApplication (void) {
        TypeId tid = m_useTcp ? TcpSocketFactory::GetTypeId () : UdpSocketFactory::GetTypeId ();
        m_socket = Socket::CreateSocket (GetNode (), tid);
        m_socket->Connect (m_peer);
        m_socket->SetRecvCallback (MakeCallback (&ChatClientApp::HandleResponse, this));
        SendChat ();
    }

    void SendChat () {
        std::string msg = "Hello from " + m_name;
        Ptr<Packet> p = Create<Packet> ((uint8_t*)msg.c_str (), msg.length ());
        m_socket->Send (p);
        Simulator::Schedule (m_interval, &ChatClientApp::SendChat, this);
    }

    void HandleResponse (Ptr<Socket> socket) {
        Ptr<Packet> packet = socket->Recv ();
        std::vector<uint8_t> buf(packet->GetSize());
        packet->CopyData (buf.data(), packet->GetSize ());
        std::string data = std::string ((char*)buf.data(), packet->GetSize ());
        
        std::cout << "[" << m_name << "] Recv From Server -> " << data << std::endl;
    }

    Ptr<Socket> m_socket;
    Address m_peer;
    Time m_interval;
    std::string m_name;
    bool m_useTcp;
};

int main (int argc, char *argv[]) {
    bool useTcp = false;
    
    CommandLine cmd;
    cmd.AddValue ("useTcp", "Set to true to use TCP, false for UDP", useTcp);
    cmd.Parse (argc, argv);

    NodeContainer nodes;
    nodes.Create (3); 

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    NetDeviceContainer d10 = p2p.Install (nodes.Get (1), nodes.Get (0));
    NetDeviceContainer d20 = p2p.Install (nodes.Get (2), nodes.Get (0));

    InternetStackHelper stack;
    stack.Install (nodes);

    Ipv4AddressHelper address;
    address.SetBase ("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer i10 = address.Assign (d10);
    
    address.SetBase ("10.2.1.0", "255.255.255.0");
    Ipv4InterfaceContainer i20 = address.Assign (d20);

    Ptr<ChatServerApp> server = CreateObject<ChatServerApp> ();
    server->Setup (9000, useTcp);
    nodes.Get (0)->AddApplication (server);

    Ptr<ChatClientApp> clientA = CreateObject<ChatClientApp> ();
    clientA->Setup (InetSocketAddress (i10.GetAddress (1), 9000), Seconds (3.0), "CLIENT_A", useTcp);
    nodes.Get (1)->AddApplication (clientA);

    Ptr<ChatClientApp> clientB = CreateObject<ChatClientApp> ();
    clientB->Setup (InetSocketAddress (i20.GetAddress (1), 9000), Seconds (5.0), "CLIENT_B", useTcp);
    nodes.Get (2)->AddApplication (clientB);

    FlowMonitorHelper flowmon;
    Ptr<FlowMonitor> monitor = flowmon.InstallAll();

    std::cout << "--- Starting Simulation (" << (useTcp ? "TCP" : "UDP") << ") ---" << std::endl;
    Simulator::Stop (Seconds (15.0));
    Simulator::Run ();
    
    monitor->SerializeToXmlFile("network-metrics.xml", true, true);
    
    Simulator::Destroy ();
    std::cout << "--- Simulation Finished ---" << std::endl;
    std::cout << "Performance metrics saved to 'network-metrics.xml'" << std::endl;

    return 0;
}
