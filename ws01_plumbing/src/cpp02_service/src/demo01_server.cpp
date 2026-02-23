/*
    需求：编写服务端，接受客户端发送请求，提取其中两个整型数据，想加后将结果相应回客户端
    流程：
        1.包含头文件；
        2.初始化ROS2客户端；
        3.自定义节点类；
          3-1.创建服务端
          3-2.回调函数解析请求数据并发送相应
        4.调用spin函数，并传入节点对象指针；
        5.资源释放。
*/
// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/srv/add_ints.hpp"

using base_interfaces_demo::srv::AddInts;
using std::placeholders::_1;
using std::placeholders::_2;
// 3.自定义节点类；
class AddIntServer: public rclcpp::Node{
public:
    AddIntServer():Node("add_ints_server_node_cpp"){
        RCLCPP_INFO(this->get_logger(),"服务端节点创建！");
        // 3-1.创建服务端
        /*
          模版：服务接口类型；
          参数：
            1.服务话题；
            2.回调函数
          返回值：服务对象指针
        */
        server_ = this->create_service<AddInts>("add_ints",std::bind(&AddIntServer::add,this, _1, _2));
    }
private:
    rclcpp::Service<AddInts>::SharedPtr server_;
    void add(const AddInts::Request::SharedPtr req, const AddInts::Response::SharedPtr res){
        // 3-2.回调函数解析请求数据并发送相应
        res->sum = req->num1 + req->num2;
        RCLCPP_INFO(this->get_logger(),"%d + %d = %d", req->num1, req->num2, res->sum);
    }
};

int main(int argc, char const *argv[])
{
    // 2.初始化ROS2客户端；
    rclcpp::init(argc,argv);
    // 4.调用spin函数，并传入节点对象指针；
    rclcpp::spin(std::make_shared<AddIntServer>());
    // 5.资源释放。
    rclcpp::shutdown();
    return 0;
}