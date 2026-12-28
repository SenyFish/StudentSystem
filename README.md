<a id="readme-top"></a>

<div align="center">
  <a href="https://github.com/SenyFish/StudentSystem">
    <img src="docs/readme/icon.png" alt="学生信息管理系统图标" width="80" height="80">
  </a>
  <h1>学生信息管理系统</h1>
  <p>
    基于 Qt 的 Windows 桌面应用<br>
    <strong>管理学生名册，按角色查看资料。</strong>
  </p>
  <p>
    <a href="https://github.com/SenyFish/StudentSystem/releases/tag/v6.0"><img alt="Windows x64" height="21" src="https://img.shields.io/badge/Windows-x64-1757B8?style=for-the-badge&amp;labelColor=102435"></a>
    <a href="#从源码构建"><img alt="Qt 6.6.3" height="21" src="https://img.shields.io/badge/Qt-6.6.3-007965?style=for-the-badge&amp;labelColor=102435"></a>
    <a href="CMakeLists.txt"><img alt="C++17" height="21" src="https://img.shields.io/badge/C%2B%2B-17-92500B?style=for-the-badge&amp;labelColor=102435"></a>
  </p>
  <p>
    <a href="https://github.com/SenyFish/StudentSystem/releases/download/v6.0/StudentSystem-Windows.zip"><strong>下载 Windows 版 v6.0（ZIP） »</strong></a>
    <br>
    <a href="#第一次运行">首次登录</a> ·
    <a href="#导入与导出">示例数据</a> ·
    <a href="#从源码构建">构建</a> ·
    <a href="https://github.com/SenyFish/StudentSystem/releases">发行记录</a>
  </p>
</div>

<details>
  <summary>目录</summary>
  <ol>
    <li><a href="#第一次运行">第一次运行</a></li>
    <li><a href="#管理学生名册">管理学生名册</a></li>
    <li><a href="#导入与导出">导入与导出</a></li>
    <li><a href="#从源码构建">从源码构建</a></li>
    <li><a href="#源码导读与致谢">源码导读与致谢</a></li>
  </ol>
</details>

## 第一次运行

1. 在 64 位 Windows 10 或 11 上[下载发行包][zip]（约 27 MiB），完整解压，保留程序旁的 DLL 和插件目录。
2. 双击 `StudentSystem.exe`。发行包已包含 Qt 运行库，无需单独安装 Qt。
3. 点登录页的「账号说明」查看演示账号。第一次可以用管理员身份登录，查看 **10 个专业的 35 名示例学生**。

| 角色 | 登录方式 | 登录后能做什么 |
| --- | --- | --- |
| 管理员 | 用户名 | 用表格管理全部学生，批量调整专业、删除记录或导入导出 CSV |
| 教师 | 用户名 | 按卡片查看本人所带专业的学生信息，只读 |
| 学生 | 名册中已有的 7 位学号 | 查看自己的信息卡片，只读 |

当前源码中，学生首次登录可留空密码或填写学号。填写其他密码会提示错误，也不会创建账号。教师请用用户名登录。已发布的 v6.0 中「账号说明」仍有旧文案，教师和学生均只能查看资料。

> [!IMPORTANT]
> 本项目仅供 Qt 学习和教学演示使用。每次启动都会重新加载示例名册。**要保留本次修改，请在退出前导出 CSV。** 演示时请使用虚构资料。

<p align="right"><a href="#readme-top">返回顶部 ↑</a></p>

## 管理学生名册

以管理员身份登录后，左侧用于录入，右侧显示名单。点表格中的一行，左侧表单就会填入这名学生的资料。

| 操作 | 怎么做 |
| --- | --- |
| 录入 | 填写 7 位数字学号和姓名，选择性别、年龄（15 至 100 岁）和专业，点「添加学生」。学号不能重复 |
| 查找 | 输入部分学号或姓名，按回车或点「搜索」。点「刷新」恢复完整名单 |
| 排序 | 点「排序」，按学号从小到大排列 |
| 更正 | 先选中一行，在左侧修改，再点「修改学生」。更改学号时也会检查是否重复 |
| 清空 | 点「清空输入」重置表单，名册中的记录会保留 |
| 删除 | 选中一行或输入学号，点「删除学生」，核对姓名和学号后确认 |

要一次调整多名学生的专业，按住 **Ctrl** 逐行点选，或用 **Shift** 连选一段。点「批量改专业」，选好新专业后点「确定修改」。同样的多选方式也适用于「批量删除」，确认前请核对人数。

<p align="right"><a href="#readme-top">返回顶部 ↑</a></p>

## 导入与导出

把下面两条虚构记录保存为 UTF-8 编码的 `demo.csv`，在管理员界面点「导入」并选择文件。

```csv
学号,姓名,性别,年龄,专业
9000101,林星禾,女,19,软件工程
9000102,江小舟,男,20,数据科学
```

刚启动时导入一次，名单应从 **35 人变成 37 人**。搜索 `90001` 可以找到这两条记录。再次导入同一文件时，程序会跳过两个已有学号。

- **导入会追加记录。** 首行表头可省略。每条记录需要 5 个非空字段，按英文逗号分列，字段内请勿使用英文逗号或换行。格式有误的行会单独列出，其他有效行仍可导入。文件读取失败或编码不符合 UTF-8 时，名册保持不变。
- **导出会保存完整名册。** 即使表格只显示搜索结果，点「导出」仍会写出全部学生，默认文件名为 `students.csv`。

重新导入时，已有学号不会被覆盖。例如，修改了示例学生的专业并导出，重启后再导入这份文件，原学号对应的示例记录仍会保留初始专业。

<p align="right"><a href="#readme-top">返回顶部 ↑</a></p>

## 从源码构建

[构建配置][cmake]要求 CMake 3.16 及以上、C++17 和 Qt 6.6 及以上的桌面套件。[Windows 工作流][workflow]使用 Qt 6.6.3 MSVC 64 位。项目直接引用 [Liniyous/ElaWidgetTools][ela]，固定在 `aecbaa7`。该版本用 `Qt6::WidgetsPrivate` 引入私有头，构建与运行时要使用同一套 Qt。

已有工作副本在更新代码后，先把子模块地址同步到本地配置，再检出项目指定的提交。

```powershell
git submodule sync --recursive
git submodule update --init --recursive
```

以下命令使用 Visual Studio 2022 的 C++ 桌面开发工具和 CMake 3.21 或更高版本。在 PowerShell 中将 `$qt` 改为本机的 Qt MSVC 套件目录。

```powershell
git clone --recurse-submodules https://github.com/SenyFish/StudentSystem.git
Set-Location StudentSystem

$qt = 'C:\Qt\6.6.3\msvc2019_64'
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DCMAKE_PREFIX_PATH=$qt" -DBUILD_TESTING=ON
cmake --build build --config Release
$env:Path = "$qt\bin;$env:Path"
ctest --test-dir build -C Release --output-on-failure
cmake --install build --config Release --component StudentRuntime --prefix "$PWD\build\stage"
& "$qt\bin\windeployqt.exe" --no-compiler-runtime .\build\stage\bin\StudentSystem.exe
.\build\stage\bin\StudentSystem.exe
```

<details>
  <summary>找不到 ElaWidgetTools 或运行库怎么办？</summary>

- 如果克隆时没有拉取子模块，在仓库根目录执行 `git submodule update --init --recursive`，确认 `ElaWidgetTools/ElaWidgetTools/CMakeLists.txt` 存在后重新配置。
- `StudentRuntime` 会把程序、ElaWidgetTools 和 MSVC 运行库放入 `build\stage\bin`。用同一套 Qt 的 `windeployqt.exe` 补齐 Qt 依赖后，可将整个 `bin` 目录复制到其他 Windows 电脑。

</details>

<p align="right"><a href="#readme-top">返回顶部 ↑</a></p>

## 源码导读与致谢

| 想了解什么 | 从哪里读起 |
| --- | --- |
| 从登录页切换到主窗口 | [程序入口][main]、[登录窗口][login]、[用户管理][users] |
| 角色决定哪些内容可见 | [主窗口][window]、[名册筛选][roster]、[只读卡片](studentcards.cpp) |
| 名册编辑与文件格式 | [学生模型][student]、[管理员界面](studenteditor.cpp)、[CSV 读写](studentcsv.cpp) |
| 对话框与交互验证 | [对话框](actiondialog.cpp)、[窗口测试](tests/tst_windows.cpp)、[名册测试](tests/tst_roster.cpp) |

界面基于 Qt Widgets 和 [ElaWidgetTools][ela]。README 采用 [Best-README-Template][template] 的结构。

<p align="right"><a href="#readme-top">返回顶部 ↑</a></p>

[zip]: https://github.com/SenyFish/StudentSystem/releases/download/v6.0/StudentSystem-Windows.zip
[main]: main.cpp
[login]: loginwindow.cpp
[window]: mainwindow.cpp
[users]: usermanager.cpp
[student]: student.h
[roster]: studentroster.cpp
[cmake]: CMakeLists.txt
[workflow]: .github/workflows/build.yml
[ela]: https://github.com/Liniyous/ElaWidgetTools/tree/aecbaa705a198cac973ed29c9bcae035ec3d4ce1
[template]: https://github.com/othneildrew/Best-README-Template
