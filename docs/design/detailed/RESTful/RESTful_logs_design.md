| Author | dongyuzhen                |
| ------ | ------------------------- |
| Date   | 2025-04-09                |
| Email  | dongyuzhen@h-partners.com |

# 方案目标

目前isula命令行可通过GRPC协议和REST与isulad服务端交互，但是REST作为connector的接口扔缺少部分接口。现为isula logs命令提供一种REST的方法与isulad服务端进行交互。

# 总体设计

isula命令行与isulad服务端交互实质上是一种Client/Sever结构，isula命令行作为客户端需发送request给isulad服务端，isulad服务端接收request并且经过解析处理之后，发送response返回给给isula客户端，最后isula客户端通过解析response来执行相关操作。

# 接口描述 

rest_container_logs() //创建isula客户端RESTful类型的request，发送给isulad服务端，接收isulad服务端发回的response并解析。
rest_logs_cb() //解析isula客户端发来的request，调用相应的服务模块，并发送response给isula客户端。


# 详细设计

## 流程图

![RESTful-logs-flowchart](../../../images/RESTful-logs.png)

## 日志流程说明

isulad_logs_response原型：
struct isulad_logs_response {
    uint32_t cc;
    char *errmsg;
};

isulad_logs_response 结构体中只包含处理成功与否的标志位以及若处理失败的错误信息，并无具体日志信息传递给客户端。具体日志的传递将由服务端负责采集日志，并由 write_func 函数流式写入 pipe 中，客户端使用 read_func 流式读取并输出到系统stdout流中

![RESTful-logs-flowchart](../../../images/RESTful-capture-logs.png)
