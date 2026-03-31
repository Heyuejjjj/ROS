import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import time

class CyclonePublisher(Node):
   def __init__(self):
       super().__init__('cyclone_publisher')
       self.publisher_ = self.create_publisher(String, 'cyclone_topic', 10)
       self.timer = self.create_timer(0.1, self.timer_callback)

   def timer_callback(self):
       msg = String()
       msg.data = f'Hello from Cyclone DDS at {time.time()}'
       self.publisher_.publish(msg)
       self.get_logger().info(f'Published: {msg.data}')
       
def main():
   rclpy.init()
   node1 = CyclonePublisher()
   rclpy.spin(node1)
   node1.destroy_node()
   rclpy.shutdown()