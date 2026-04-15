#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "my_custom_msgs/msg/custom_data.hpp"
class CycloneListener : public rclcpp::Node {
public:
  CycloneListener() : Node("cyclone_listener") {
    lost_count_ = 0;
    expected_seq_ = 0;
    dropped=0;
    is_first_msg_ = true;
   
     auto qos_profile = rclcpp::QoS(rclcpp::KeepLast(50)) // 
                            .reliable()                   // Reliability: BEST_EFFORTreliable
                            .durability(rclcpp::DurabilityPolicy::Volatile)// Durability: TRANSIENT_LOCAL
                            .deadline(std::chrono::milliseconds(1000))   // 
                            .lifespan(std::chrono::seconds(1)); 
      qos_profile.liveliness(rclcpp::LivelinessPolicy::ManualByTopic);
      qos_profile.liveliness_lease_duration(std::chrono::milliseconds(400));
      rclcpp::SubscriptionOptions sub_opts;
      sub_opts.event_callbacks.deadline_callback = [this](rmw_requested_deadline_missed_status_t & info) 
      {
                (void)info;  
                RCLCPP_WARN(this->get_logger(), "订阅者: Deadline超时！超过100ms未收到数据");
      };
      sub_opts.event_callbacks.liveliness_callback = [this]( rmw_liveliness_changed_status_t & info) 
      {
                  (void)info; 
                  RCLCPP_WARN(this->get_logger(), "订阅者: 发布者失活");
      };
      subscription_ = this->create_subscription<my_custom_msgs::msg::CustomData>(
            "dds_to_ros_topic",                               // 话题名
            qos_profile,                                      // QoS 配置
            std::bind(&CycloneListener::topic_callback, this, std::placeholders::_1),  // 回调
            sub_opts                                         // 订阅选项
        ); 
  }
private:
    void topic_callback(const my_custom_msgs::msg::CustomData::SharedPtr msg) 
    {
         
        auto now = this->now();
        auto stamp = rclcpp::Time(msg->header.stamp);
        double latency_ms = (now - stamp).seconds() * 1000.0;
        if (is_first_msg_) {
          //expected_seq_ = msg->seq;
          is_first_msg_ = false;
          expected_seq_ = msg->seq + 1;
          RCLCPP_INFO(this->get_logger(), "First message received, seq: %u", msg->seq);
          return; // 或者跳过丢包检测
                          }     
        //跳包检测
        if (expected_seq_ > 0 && msg->seq > expected_seq_) {
            uint32_t dropped = msg->seq - expected_seq_;
            lost_count_ += dropped;
            RCLCPP_WARN(this->get_logger(), "检测到丢包! 期望序号: %d, 实际序号: %d. 累计丢失: %d", 
                        expected_seq_, msg->seq, lost_count_);
        }
        expected_seq_ = msg->seq + 1;

        RCLCPP_INFO(this->get_logger(), "收到 Seq: %d, 延迟: %.2f ms", msg->seq, latency_ms);
        //std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
  rclcpp::Subscription<my_custom_msgs::msg::CustomData>::SharedPtr subscription_;
  uint32_t lost_count_;
  uint32_t dropped; 
  uint32_t expected_seq_;
  bool is_first_msg_;
};

int main(int argc, char * argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CycloneListener>());
  rclcpp::shutdown();
  return 0;
}





