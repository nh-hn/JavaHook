# YAHFA

## 原理

获取`ArtMethod`结构体，通过修改`entry_point_from_quick_compiled_code`，通过修改标志位**阻止 JIT/AOT 编译**，**清除预编译标志**，**清除快速解释器调用标志**最终将函数的标志位修改为`native`方法，让其必然跳转至`entry_point_from_quick_compiled_code_`执行对应跳板逻辑进行`hook`。

## 文件结构

`HookMain.c`：实现获取`artmethod`，修改标志位，`SDK29`版本下`artmethod`内一些值与跳板数组的初始化，以及实现`hook`。

`trampoline.c`：与`trampoline`相关。

`utils.h`：读写方法的封装，`artmethod`变量的声明。

`HookMain.java`：`java`层`Hook`方法的封装。

`MainActivity.java`：测试`hook`。