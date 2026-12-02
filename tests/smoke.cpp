#include "../src/Synapse.h"
#include <cassert>
struct Screen : SYNAPSE::APP { void build() override { assert(os); } };
int main() {
  SYNAPSE os; os.system.bootSequence(os); assert(os.system.pins.sda==-1);
  assert(os.gpu.frameBuffer.create(16,16));
  assert(os.TaskManager.registerApp(1,"Screen",[]{return std::unique_ptr<SYNAPSE::APP>(new Screen); }));
  assert(os.TaskManager.launchApp(1)); os.tock(0); assert(os.TaskManager.focusedAppAddress==1);
  int s=os.gpu.foundry.create(1,2,2); assert(s>=0); os.gpu.foundry.sprites[s].image.clear(123); os.tock(1); assert(os.gpu.frameBuffer.pixels[0]==123);
  int n=0; os.chronos.addTask("test",10,[&]{++n;},0xfffffffau); os.tock(4); assert(n==1);
  std::string value; os.oskb.open(1,"a",4,[&](const std::string& v){value=v;}); os.oskb.key('b');os.oskb.ok();assert(value=="ab");
  os.TaskManager.archive[1]->exitRequested=true;os.tock(5);assert(!os.TaskManager.archive[1]);assert(!os.gpu.foundry.sprites[s].used);
}
