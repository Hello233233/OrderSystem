# 订货系统 (OrderSystem)

基于 Qt + C++ 的桌面端订货管理系统。

## 功能

- **登录/注册** — 用户认证，区分客户和管理员角色
- **商品浏览与搜索** — 客户端商品目录、购物车、下单
- **订单管理** — 创建订单、状态流转、取消订单
- **后台管理** — 商品管理、订单处理、库存视图

## 技术栈

- C++17
- Qt (Widgets + SQL)
- CMake 3.16+
- SQLite

## 项目结构

```
├── domain/      领域模型 (Order, Product, User, Category)
├── dal/         数据访问层 (DatabaseManager, Repository)
├── ui/          UI 界面 (LoginDialog, CustomerWindow, AdminWindow, ...)
├── tests/       单元测试
├── docs/        设计文档
└── main.cpp     应用入口
```

## 设计文档

- [用例分析](./用例分析-订货系统.txt)
- [类图](./类图-订货系统.txt)
- [UI设计](./UI设计-订货系统.txt)
- [架构与数据库](./架构与数据库-订货系统.txt)

## 构建

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## 运行测试

```bash
cd build && ctest
```
