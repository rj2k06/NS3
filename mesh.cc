#include "ns3/core-module.h" 
#include "ns3/network-module.h" 
#include "ns3/point-to-point-module.h" 
#include "ns3/mobility-module.h" 
#include "ns3/netanim-module.h" 
 
using namespace ns3; 
 
int main () { 
 
    NodeContainer nodes; 
    nodes.Create(16); 
 
    PointToPointHelper p2p; 
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps")); 
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms")); 
 
    // Full mesh connections 
    for (uint32_t i = 0; i < 16; i++) { 
        for (uint32_t j = i + 1; j < 16; j++) { 
            p2p.Install(nodes.Get(i), nodes.Get(j)); 
        } 
    } 
 
    // ---- Arrange nodes in grid ---- 
    MobilityHelper mobility; 
    Ptr<ListPositionAllocator> pos = CreateObject<ListPositionAllocator>(); 
 
    int gridSize = 4; 
    double spacing = 30.0; 
 
    for (int i = 0; i < 16; i++) { 
        int row = i / gridSize; 
        int col = i % gridSize; 
        pos->Add(Vector(col * spacing + 50, row * spacing + 50, 0)); 
    } 
 
    mobility.SetPositionAllocator(pos); 
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel"); 
    mobility.Install(nodes); 
 
    AnimationInterface anim("mesh.xml"); 
 
    Simulator::Run(); 
    Simulator::Destroy(); 
} 
