#include "ns3/core-module.h" 
#include "ns3/network-module.h" 
#include "ns3/point-to-point-module.h" 
#include "ns3/mobility-module.h" 
#include "ns3/netanim-module.h" 
 
using namespace ns3; 
 
int main () { 
 
    NodeContainer nodes; 
    nodes.Create(15); 
 
    PointToPointHelper p2p; 
    p2p.SetDeviceAttribute ("DataRate", StringValue ("10Mbps")); 
    p2p.SetChannelAttribute ("Delay", StringValue ("5ms")); 
 
    // Connect nodes in a ring 
    for (int i = 0; i < 14; i++) { 
        p2p.Install(nodes.Get(i), nodes.Get(i+1)); 
    } 
 
    // Last node connects back to first 
    p2p.Install(nodes.Get(14), nodes.Get(0)); 
 
    // ---- Arrange nodes in circle ---- 
    MobilityHelper mobility; 
    Ptr<ListPositionAllocator> pos = CreateObject<ListPositionAllocator>(); 
 
    double radius = 50.0; 
    for (int i = 0; i < 15; i++) { 
        double angle = 2 * M_PI * i / 15; 
        pos->Add(Vector(radius * cos(angle) + 100, 
                        radius * sin(angle) + 100, 
                        0)); 
    } 
 
    mobility.SetPositionAllocator(pos); 
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel"); 
    mobility.Install(nodes); 
 
    AnimationInterface anim("ring1.xml"); 
 
    Simulator::Run(); 
    Simulator::Destroy(); 
} 
