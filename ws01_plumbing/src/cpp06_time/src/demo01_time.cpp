/*
    需求：
    流程：
        1.包含头文件；
        2.初始化ROS2客户端；
        3.自定义节点类；
          
        4.调用spin函数，并传入节点对象指针；
        5.资源释放。
*/
// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;
// 3.自定义节点类；
class MyNode: public rclcpp::Node{
public:
    MyNode():Node("time_node_cpp"){
        // demo_rate();
        demo_time();
        
    }
private:
  // 演示 Time的使用
  void demo_time(){
    //1. 创建Time对象
    rclcpp::Time t1(500000000L);
    rclcpp::Time t2(2, 500000000L);
    // rclcpp::Time right_now = this->get_clock()->now();
    rclcpp::Time right_now = this->now();

    //2. 调用Time对象的函数
    RCLCPP_INFO(this->get_logger(),"s = %.2f, ns = %ld", t1.seconds(), t1.nanoseconds());
    RCLCPP_INFO(this->get_logger(),"s = %.2f, ns = %ld", t2.seconds(), t2.nanoseconds());
    RCLCPP_INFO(this->get_logger(),"s = %.2f, ns = %ld", right_now.seconds(), right_now.nanoseconds());
  }

  // 演示 Rate的使用
  void demo_rate(){
      //1. 创建Rate对象
      rclcpp::Rate rate1(500ms);  //设置休眠时间
      rclcpp::Rate rate2(1.0);    //设置执行频率
      //2. 调用Rate的sleep函数
      while(rclcpp::ok())
      {
        RCLCPP_INFO(this->get_logger(),"----------------");
        // rate1.sleep();
        rate2.sleep();
      }
  }
};

int main(int argc, char const *argv[])
{
    // 2.初始化ROS2客户端；
    rclcpp::init(argc,argv);
    // 4.调用spin函数，并传入节点对象指针；
    rclcpp::spin(std::make_shared<MyNode>());
    // 5.资源释放。
    rclcpp::shutdown();
    return 0;
}