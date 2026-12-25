# 测试规范

本文规定 C++/Qt 项目的测试代码目录、命名、分层和构建接入方式。测试代码与产品代码分离，但目录和命名应保持可追溯关系，使维护者能够根据被测文件快速定位测试。

## 1. 测试目录位置

正式测试代码放在与 `src/` 同级的 `test/` 目录中：

```text
project/
├── src/
└── test/
```

`test/` 不属于运行时架构层，生产代码不得依赖测试代码。测试专用的 fake、mock、fixture 和测试资源也放在 `test/` 下，禁止混入 `src/`。

## 2. 测试分层

测试目录按测试目的划分为三层。目录名称固定使用小写英文：

| 目录 | 测试对象 | 主要约束 |
| --- | --- | --- |
| `test/unit/` | 单个类、函数、实体或服务 | 使用内存数据和测试替身，不访问真实数据库、网络或设备 |
| `test/component/` | 多个模块协作的组件 | 验证模块之间的接口、状态转换和 Qt 对象交互 |
| `test/integration/` | 外部依赖或完整业务流程 | 使用隔离数据库、临时目录、测试服务器或明确的测试环境 |

端到端测试只有在项目确实需要验证完整用户流程时才增加。它们应放在 `test/e2e/`，只覆盖关键流程，不替代单元测试和组件测试。

## 3. 目录层级和源码映射

测试目录应先按测试层划分，再按被测架构层或模块划分。项目规模较小时可以省略中间层，但同一测试层中的目录必须保持一致。

推荐结构：

```text
src/
├── domain/
│   ├── entities/order.cpp
│   └── services/order_service.cpp
├── presentation/
│   └── view_models/order_view_model.cpp
└── infrastructure/
    └── database/order_repository.cpp

test/
├── unit/
│   └── domain/
│       ├── entities/order_test.cpp
│       └── services/order_service_test.cpp
├── component/
│   └── presentation/
│       └── view_models/order_view_model_test.cpp
└── integration/
    └── infrastructure/
        └── database/order_repository_test.cpp
```

目录映射规则如下：

- `src/domain/` 对应 `test/unit/domain/`，需要跨模块协作时使用 `test/component/domain/`。
- `src/presentation/` 对应 `test/component/presentation/`。
- `src/infrastructure/` 对应 `test/integration/infrastructure/`，不依赖外部资源时可补充 `test/unit/infrastructure/`。
- `src/ui/` 的 Widget 或 QML 交互测试放在 `test/component/ui/`。
- `src/app/` 通常只在 `test/e2e/` 验证组合根行为，不为 `main.cpp` 单独编写单元测试。

不要求测试目录逐字复制 `src/` 的全部层级。只有当层级能表达被测模块边界或改善定位时才保留。

## 4. 文件和测试命名

测试文件名必须以被测源文件的基础名称开头，并以 `_test.cpp` 结尾：

| 被测文件 | 测试文件 |
| --- | --- |
| `src/domain/entities/order.cpp` | `test/unit/domain/entities/order_test.cpp` |
| `src/domain/services/order_service.cpp` | `test/unit/domain/services/order_service_test.cpp` |
| `src/presentation/view_models/order_view_model.cpp` | `test/component/presentation/view_models/order_view_model_test.cpp` |

命名规则如下：

- 文件名使用小写英文和下划线。
- 一个测试文件主要对应一个被测类或一个紧密相关的自由函数集合。
- 测试类、fixture 或测试套件使用被测类型名称加 `Test`，例如 `OrderServiceTest`。
- 测试名称描述行为和条件，不描述实现细节，例如 `RejectsExpiredOrder` 或 `ReturnsEmptyResultWhenNoMatch`。
- 不使用 `test1`、`new_test`、`temp` 等无法表达测试对象的名称。

## 5. 测试内容要求

- 新增公共 API 必须覆盖正常路径、边界条件和可观察的错误路径。
- 修复缺陷必须先有能够复现原问题的测试，再修改实现。
- Domain 测试不得启动 `QApplication`、访问真实网络或连接真实数据库。
- 依赖外部服务的代码必须通过接口注入 fake、mock 或内存实现。
- 测试应验证公开行为、返回值、错误码、状态变化和信号结果，不依赖私有成员或内部调用次数。
- 每个测试只验证一个主要行为，失败时应能直接看出原因。
- 测试数据应在测试中创建或由明确的 fixture 提供，禁止依赖开发者本机路径、时间和环境变量。
- 测试必须可重复运行，不能依赖测试执行顺序。

## 6. Qt 测试

- Widget、Model、Signal/Slot 和 QObject 生命周期测试使用项目指定的 Qt Test 或兼容测试框架。
- GUI 测试只验证展示、输入和状态通知，业务规则应在 Domain 或 Service 测试中覆盖。
- 需要事件循环的测试必须明确创建和销毁 Qt 应用对象，并避免依赖真实窗口显示。
- 异步操作必须等待明确的信号、状态或超时结果，禁止使用无条件延时掩盖竞态。
- Qt 自动生成的 `moc_*.cpp`、`ui_*.h` 和 `qrc_*.cpp` 不属于手写测试文件。

## 7. CMake 和 CTest

测试目标必须由 `BUILD_TESTING` 控制，并通过 CTest 注册。测试目标只链接被测目标、测试框架和测试替身，不复制生产源文件列表。具体构建写法见 [CMake 编码规范](cmake-guidelines.md)。

测试名称应能表达测试层和被测模块，例如：

```cmake
# 注册 Domain 单元测试目标。
add_test(NAME unit_domain_order COMMAND order_test)
# 注册 Presentation 组件测试目标。
add_test(NAME component_presentation_order_view_model COMMAND order_view_model_test)
```

## 8. 提交前检查

- [ ] 测试代码位于与 `src/` 同级的 `test/` 目录。
- [ ] 测试目录按 `unit`、`component`、`integration` 或必要的 `e2e` 划分。
- [ ] 测试文件名与被测文件保持可追溯关系，并使用 `_test.cpp` 后缀。
- [ ] 新增 API、修复缺陷和边界行为都有对应测试。
- [ ] 测试不依赖本机路径、执行顺序或真实外部服务。
- [ ] 测试目标已接入 CTest，并能在干净构建目录中运行。

## 参考资料

- [CMake/CTest 官方文档](https://cmake.org/cmake/help/latest/manual/ctest.1.html)
- [GoogleTest Primer](https://google.github.io/googletest/primer.html)
- [Qt Test 模块文档](https://doc.qt.io/qt-5.15/qttest-index.html)
- [项目架构规范](architecture.md)
- [目录结构规范](module-structure.md)
