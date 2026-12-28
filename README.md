# ROS 2 Action 计数器

## 1. 功能介绍

客户端向服务端发送目标计数值，服务端每秒计数一次，
通过 Feedback 返回当前进度，并通过 Result 返回最终计数。

支持以下三种情况：
- 正常完成：计数达到目标值。
- 非法目标：目标值小于或等于 0 时拒绝请求。
- 主动取消：客户端在计数达到 3 时发送取消请求。

## 2. 功能包结构

- my_interfaces：定义自定义 Action 接口。
- num_demo：实现 Action 服务端和客户端。

## 3. 编译

在工作空间中执行：

```bash
cd ~/ros2_ws
colcon build --packages-up-to num_demo
source install/setup.bash
```

## 4. 运行

终端一：启动服务端。

```bash
source ~/ros2_ws/install/setup.bash
ros2 run num_demo action_server
```

终端二：启动客户端。

```bash
source ~/ros2_ws/install/setup.bash
ros2 run num_demo action_client
```

## 5. 测试结果

- 正常完成：目标值为 10，最终计数为 10。
- 非法目标：目标值为 0，服务端拒绝请求。
- 主动取消：目标值为 10，计数达到 3 时取消，
  最终计数为 3。

## 6. Action 接口

- Goal：target，目标计数值。
- Feedback：current_count，当前计数值。
- Result：final_count，最终计数值。