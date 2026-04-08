#include "ns3/core-module.h" 
#include "ns3/network-module.h" 
#include "ns3/csma-module.h" 
#include "ns3/mobility-module.h" 
#include "ns3/netanim-module.h" 
 
using namespace ns3; 
 
int main () { 
 
    NodeContainer nodes; 
    nodes.Create(20); 
 
    // BUS channel 
    CsmaHelper csma; 
    csma.SetChannelAttribute ("DataRate", StringValue ("100Mbps")); 
    csma.SetChannelAttribute ("Delay", TimeValue (NanoSeconds (6560))); 
 
    csma.Install(nodes); 
 
    // ---- Position nodes in straight line ---- 
    MobilityHelper mobility; 
 
    Ptr<ListPositionAllocator> positionAlloc = CreateObject<ListPositionAllocator>(); 
 
    for (int i = 0; i < 20; i++) { 
        positionAlloc->Add (Vector (i * 20.0, 50.0, 0.0));   // x increases → straight line 
    } 
 
    mobility.SetPositionAllocator(positionAlloc); 
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel"); 
    mobility.Install(nodes); 
 
    // NetAnim file 
    AnimationInterface anim("bus.xml"); 
 
    Simulator::Run(); 
    Simulator::Destroy(); 
}
