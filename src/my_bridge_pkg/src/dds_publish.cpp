#include <dds/dds.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include "String.hpp" 
#include "CustomData.hpp"
class OfferedDeadlineListener : public dds::pub::DataWriterListener<my_custom_msgs::msg::dds_::CustomData_> {
public:
    void on_offered_deadline_missed(
        dds::pub::DataWriter<my_custom_msgs::msg::dds_::CustomData_>& /* writer */, // [修复] 注释掉变量名消除警告
        const dds::core::status::OfferedDeadlineMissedStatus& status) override {
        std::cout << "⚠️ 原生DDS发布者: 违背承诺 (OFFERED DEADLINE MISSED)! 总次数: " 
                  << status.total_count() << std::endl;
    }
    void on_offered_incompatible_qos(
        dds::pub::DataWriter<my_custom_msgs::msg::dds_::CustomData_>&,
        const dds::core::status::OfferedIncompatibleQosStatus&) override {
        
    }
    
    void on_liveliness_lost(
        dds::pub::DataWriter<my_custom_msgs::msg::dds_::CustomData_>& ,
        const dds::core::status::LivelinessLostStatus& ) override {
    
    }
    
    // 必须实现的纯虚函数 - 匹配状态
    void on_publication_matched(
        dds::pub::DataWriter<my_custom_msgs::msg::dds_::CustomData_>& ,
        const dds::core::status::PublicationMatchedStatus&) override {
    }
};
int main()
{
    std::cout << "=== Native Cyclone DDS Publisher Started ===" << std::endl;

    try
    {
        // 1. 创建 DomainParticipant
        dds::domain::DomainParticipant participant(0);
       
        // 2. 创建话题
        dds::topic::Topic<my_custom_msgs::msg::dds_::CustomData_> topic(participant, "rt/dds_to_ros_topic");

        // 3. 创建发布者
        dds::pub::Publisher publisher(participant);
        
        // =========================================================
        // 1. 对比实验
        // =========================================================
        dds::pub::qos::DataWriterQos wqos1 = publisher.default_datawriter_qos();
        wqos1   << dds::core::policy::Reliability(dds::core::policy::ReliabilityKind::RELIABLE)
                << dds::core::policy::Durability(dds::core::policy::DurabilityKind::VOLATILE)
                << dds::core::policy::History::KeepLast(10)
                << dds::core::policy::Deadline(dds::core::Duration(1,0))  // 100ms
                << dds::core::policy::Lifespan(dds::core::Duration(1, 0));
        wqos1.policy(dds::core::policy::Liveliness(
                    dds::core::policy::LivelinessKind::MANUAL_BY_TOPIC,
                    dds::core::Duration(0, 400000000)//0.s
                    ));
        dds::pub::qos::DataWriterQos wqos2 = publisher.default_datawriter_qos();
        wqos2   << dds::core::policy::Reliability(dds::core::policy::ReliabilityKind::BEST_EFFORT)
                << dds::core::policy::Durability(dds::core::policy::DurabilityKind::VOLATILE)
                << dds::core::policy::History::KeepLast(10)
                << dds::core::policy::Deadline(dds::core::Duration(0, 150000000))
                << dds::core::policy::Lifespan(dds::core::Duration(1, 0));
        // 使用配置创建 DataWriter
        dds::pub::DataWriter<my_custom_msgs::msg::dds_::CustomData_> writer(publisher, topic, wqos1);
        OfferedDeadlineListener listener;
        writer.listener(&listener, dds::core::status::StatusMask::offered_deadline_missed());
        // String消息
        //std_msgs::msg::dds_::String_ msg;
        // 数组消息
        uint32_t count =0;
        std::array<uint8_t, 256> dummy_payload = {0xFF}; //模拟传感器数据
        for (int cycle = 0; cycle < 3; cycle++) {
        while (count < 500)
        {
            count++;
            my_custom_msgs::msg::dds_::CustomData_ msg;
            msg.seq(count);
            // 填充时间戳
            auto now = std::chrono::system_clock::now();
            auto duration = now.time_since_epoch();
            auto sec = std::chrono::duration_cast<std::chrono::seconds>(duration);
            auto nanosec = std::chrono::duration_cast<std::chrono::nanoseconds>(duration - sec);
           // 组装 Time_
            builtin_interfaces::msg::dds_::Time_ stamp;
            stamp.sec(sec.count());
            stamp.nanosec(nanosec.count());
            // Header_
            std_msgs::msg::dds_::Header_ header;
            header.stamp(stamp);             
            header.frame_id("native_frame"); 
            msg.header(header);
            
            msg.payload(dummy_payload);
            writer.write(msg); 
            std::this_thread::sleep_for(std::chrono::milliseconds(20));  // 20ms = 50Hz
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        count=0;
    }
    }
    catch (const dds::core::Exception& e)
    {
        std::cerr << "DDS 异常: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}