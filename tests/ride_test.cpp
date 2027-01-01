#include "ride.h"
#include "payment.h"
#include <cassert>
#include <cstdio>
int main(){
 Ride r;
 using E=Ride::Entry;
 assert(Ride::entry(true,false,5100)==E::Wait);
 assert(Ride::entry(true,true,5400)==E::Seated);
 assert(Ride::entry(false,false,21000)==E::Timeout);
 Payment gate;
 assert(!Ride::canOffer(false,true,false,false,true));
 assert(!gate.pressed(false,4096,true));
 assert(r.phoneBusy(10000,true));
 assert(r.phoneBusy(10899,false));
 assert(!Ride::canOffer(true,true,true,false,true));
 assert(!Ride::canOffer(true,true,false,true,true));
 assert(!r.phoneBusy(10900,false));
 assert(!gate.pressed(true,4096,false));
 assert(!gate.pressed(true,0,false));
 assert(gate.pressed(true,4096,true));
 assert(r.transientLoss(1,true,true)&&r.transientLoss(3000,true,true));
 assert(!r.transientLoss(3501,true,true));
 assert(!r.transientLoss(3502,false,false));
 assert(r.transientLoss(4000,true,false)&&!r.transientLoss(5200,true,false));
 assert(r.holdForCall(6000,true,true));
 assert(r.holdForCall(66000,true,true));
 assert(!r.holdForCall(67000,false,true));
 assert(r.transientLoss(67000,true,false));
 assert(!r.holdForCall(68000,true,false));
 puts("Early departure, phone grace, delayed seat and fresh payment input OK");
}
