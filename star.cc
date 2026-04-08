#include "ns3/core-module.h" 
#include "ns3/network-module.h" 
#include "ns3/point-to-point-module.h" 
#include "ns3/netanim-module.h" 
 
using namespace ns3; 
 
int main () { 
 
    NodeContainer hub; 
    hub.Create(1); 
 
    NodeContainer nodes; 
    nodes.Create(15); 
 
    PointToPointHelper p2p; 
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps")); 
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms")); 
 
    for (uint32_t i = 0; i < 15; i++) { 
        p2p.Install(hub.Get(0), nodes.Get(i)); 
    } 
 
    AnimationInterface anim("star.xml"); 
 
    Simulator::Run(); 
    Simulator::Destroy(); 
} 
