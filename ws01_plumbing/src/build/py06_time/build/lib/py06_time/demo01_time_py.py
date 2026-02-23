"""  
    需求：
    流程：
        1.导包；
        2.初始化ROS2客户端；
        3.自定义节点类；
          
        4.调用spin函数，并传入节点对象指针；
        5.资源释放。


"""  
# 1.导包；
import rclpy
from rclpy.node import Node
import threading
from rclpy.time import Time

# 3.自定义节点类；
class MyNode(Node):
    def __init__(self):
        super().__init__("time_node_py")
        # self.demo_rate()
        self.demo_time()

    def demo_time(self):
        #1. 创建Time对象
        t1 = Time(seconds=5, nanoseconds=500000000)
        right_now = self.get_clock().now()

        #2. 调用Time函数
        self.get_logger().info("s = %.2f, ns = %d" % (t1.seconds_nanoseconds()[0], t1.seconds_nanoseconds()[1]))
        self.get_logger().info("s = %.2f, ns = %d" % (right_now.seconds_nanoseconds()[0], right_now.seconds_nanoseconds()[1]))
        self.get_logger().info("ns = %d" % t1.nanoseconds)
        self.get_logger().info("ns = %d" % right_now.nanoseconds)

    def demo_rate(self):
        #1. 创建Rate对象
        self.rate = self.create_rate(1.0)
        #2. 调用Rate的sleep函数 ---导致程序阻塞
        # 解决方案1：使用time进行休眠
        # while rclpy.ok():
        #     self.get_logger().info("++++++++++++++")
            # self.rate.sleep()

        # 解决方案2：创建子线程实现运行频率控制
        thread = threading.Thread(target=self.do_some)
        thread.start()

    def do_some(self):
        while rclpy.ok():
            self.get_logger().info("++++++++++++++")
            self.rate.sleep()

 
def main():
    # 2.初始化ROS2客户端；
    rclpy.init()
    # 4.调用spin函数，并传入节点对象指针；
    rclpy.spin(MyNode())
    # 5.资源释放。
    rclpy.shutdown()

if __name__ == '__main__':
    main()