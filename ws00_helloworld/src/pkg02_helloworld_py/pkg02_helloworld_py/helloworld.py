import rclpy
from rclpy.node import Node

# method 1 (not recommended)
# def main():
# 	#初始化 ROS2
# 	rclpy.init()
# 	#创建节点
# 	node = rclpy.create_node("helloworld_py_node")
# 	#输出文本
# 	node.get_logger().info("hello world!")
# 	#释放资源
# 	rclpy.shutdown()
	
# if __name__ == "__main__":
# 	main()

# method 2 (recommended)
class MyNode(Node):
    def __init__(self):
        super().__init__("hello_node_py")
        self.get_logger().info("hello world!(inherit)")
    

def main():
    rclpy.init()
    node = MyNode()
    rclpy.shutdown()
    
if __name__ == "__main__":
	main()
    