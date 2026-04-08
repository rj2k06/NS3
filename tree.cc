#include "ns3/core-module.h" 
#include "ns3/network-module.h" 
#include "ns3/point-to-point-module.h" 
#include "ns3/mobility-module.h" 
#include "ns3/netanim-module.h" 
 
using namespace ns3; 
 
int main () { 
 
    NodeContainer nodes; 
    nodes.Create(25); 
 
    PointToPointHelper p2p; 
    p2p.SetDeviceAttribute ("DataRate", StringValue ("10Mbps")); 
    p2p.SetChannelAttribute ("Delay", StringValue ("3ms")); 
 
    // ---- Tree structure ---- 
    int parent = 0; 
 
    for (int i = 1; i < 25; i++) { 
        p2p.Install(nodes.Get(parent), nodes.Get(i)); 
 
        if (i % 2 == 0) { 
            parent++; 
        } 
    } 
 
    // ---- Arrange nodes in tree shape ---- 
    MobilityHelper mobility; 
    Ptr<ListPositionAllocator> pos = CreateObject<ListPositionAllocator>(); 
 
    // Root 
    pos->Add(Vector(150, 20, 0)); 
 
    // Level 1 
    pos->Add(Vector(80, 60, 0)); 
    pos->Add(Vector(220, 60, 0)); 
 
    // Level 2 
    pos->Add(Vector(40, 110, 0)); 
    pos->Add(Vector(120, 110, 0)); 
    pos->Add(Vector(180, 110, 0)); 
    pos->Add(Vector(260, 110, 0)); 
 
    // Remaining nodes (spread below) 
    double x = 20; 
    double y = 170; 
 
    for (int i = 7; i < 25; i++) { 
        pos->Add(Vector(x, y, 0)); 
        x += 30; 
 
        if (x > 280) { 
            x = 20; 
            y += 40; 
        } 
    } 
 
    mobility.SetPositionAllocator(pos); 
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel"); 
    mobility.Install(nodes); 
 
    AnimationInterface anim("tree.xml"); 
 
    Simulator::Run(); 
    Simulator::Destroy(); 
} 
