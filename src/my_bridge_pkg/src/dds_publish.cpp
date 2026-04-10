#include <dds/dds.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include "String.hpp" 
int main()
{
    std::cout << "=== Native Cyclone DDS Publisher Started ===" << std::endl;

    try
    {
        // 1. 创建 DomainParticipant
        dds::domain::DomainParticipant participant(0);

        // 2. 创建话题
        dds::topic::Topic<std_msgs::msg::dds_::String_> topic(participant, "rt/dds_to_ros_topic");

        // 3. 创建发布者
        dds::pub::Publisher publisher(participant);
        dds::pub::qos::DataWriterQos wqos = publisher.default_datawriter_qos();
        wqos << dds::core::policy::Reliability::Reliable()      // 可靠传输
             << dds::core::policy::Durability::Volatile()       // 不保留历史
             << dds::core::policy::History::KeepLast(10);       // 队列深度 10
        
        // 使用配置创建 DataWriter
        dds::pub::DataWriter<std_msgs::msg::dds_::String_> writer(publisher, topic, wqos);

        // 4. 发送循环
        std_msgs::msg::dds_::String_ msg;
        int count = 0;

        while (true)
        {
            msg.data("Hello ROS 2! I am Native DDS. Count: " + std::to_string(count++));
            writer.write(msg); 
            std::cout << "[DDS 发送] " << msg.data() << std::endl;    
            std::this_thread::sleep_for(std::chrono::seconds(1)); 
        }
    }
    catch (const dds::core::Exception& e)
    {
        std::cerr << "DDS 异常: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}