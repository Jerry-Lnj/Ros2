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

# 3.自定义节点类；
class ParamClient(Node):
    def __init__(self):
        super().__init__("psaram_client_node_py")
        self.get_logger().info("参数客户端！")

def main():
    # 2.初始化ROS2客户端；
    rclpy.init()
    # 4.调用spin函数，并传入节点对象指针；
    rclpy.spin(ParamClient())
    # 5.资源释放。
    rclpy.shutdown()

if __name__ == '__main__':
    main()