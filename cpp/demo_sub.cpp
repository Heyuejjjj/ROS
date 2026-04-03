#include <iostream>
#include <cstdint>
#include <dds/dds.hpp>
#include "exampledata.hpp"
using namespace dds::domain;
using namespace dds::topic;
using namespace dds::sub;

int main(int, char**)
{
  const int domain_id = 0;

  // 1) Create participant and subscriber
  dds::domain::DomainParticipant dp(domain_id);
  dds::sub::Subscriber sub(dp);

  using Cmd = ExampleModule::Message;

  // 2) Create topic and reader
  dds::topic::Topic<Cmd> topic(dp, "demo_cmd");
  dds::sub::DataReader<Cmd> reader(sub, topic);

  // 3) Poll and take samples 
  std::cout<<"sub start."<<std::endl;
  while (true) {
    auto samples = reader.take();
    for (auto const& s : samples) {
      if (!s.info().valid()) continue;
      const auto& msg = s.data();
      std::cout << "Received msg: " << msg.msg() << std::endl;
      }
    }
  return 0;
}