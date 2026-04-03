// motor_pub.cpp  -- CycloneDDS isocpp2 accessor style publisher
#include <chrono>
#include <thread>
#include <cstdint>
#include <dds/dds.hpp>

// Generated headers (from idlc -l cxx)
#include "exampledata.hpp"

using namespace dds::domain;
using namespace dds::topic;
using namespace dds::pub;

int main(int, char**)
{
  // Use the same Domain ID across all participants
  const int domain_id = 0;

  // 1) Create participant and publisher
  dds::domain::DomainParticipant dp(domain_id);
  dds::pub::Publisher pub(dp);

  // 2) Type aliases
  using Cmd  = ExampleModule::Message;
  
  // 3) Create topic and writer
  dds::topic::Topic<Cmd> topic(dp, "demo_cmd");
  dds::pub::DataWriter<Cmd> writer(pub, topic);

  std::cout << "waiting discovery..." << std::endl;
  std::this_thread::sleep_for(std::chrono::seconds(2));
  std::cout << "start writing." << std::endl;

  uint32_t count = 0;

  while (true)
  {
      Cmd msg;
      std::string text = "hello world " + std::to_string(count);
      msg.msg(text);
      writer.write(msg);
      count++;
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
      
  }
}