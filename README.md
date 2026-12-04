# Part 7　患者增改与选做

对话框校验与自定义代理，改到第三版才对。

东莞理工学院 计算机科学与技术学院　Qt 应用程序开发　实验三

开发者：林家威　学号：2024414300111

本工程实现实验文档要求的“医院诊疗系统用户信息管理”，采用 MVC 分层：`model/` 负责数据访问与
业务校验，`view/` 只负责展示与交互，数据库为 MySQL，界面使用 QStackedWidget + QTableView/Model。

## 一、工程按 7 个部分提交

仓库按实验步骤拆成 7 个阶段，每个阶段一个提交、一个同名标签（tag），与实验报告“实验步骤及结果”一一对应：

| 部分 | 提交内容 | 主要文件 |
| --- | --- | --- |
| Part 1 | 数据库设计（Navicat 建库建表 + 初始数据） | `db/hospital.sql` |
| Part 2 | 初步 UI：登录页骨架与全局样式表 | `main.cpp`、`view/loginwidget.*` |
| Part 3 | 界面切换：QStackedWidget + 代码化工具栏 | `view/mainwindow.*`、`view/welcomewidget.*` |
| Part 4 | 添加数据库支持：连接单例 + 连接设置对话框 | `model/database.*`、`view/connectiondialog.*` |
| Part 5 | 登录控制：凭据校验、注册、当前用户 | `model/userrepository.*`、`view/loginwidget.*` |
| Part 6 | 患者列表显示、查询、删除 | `model/patientrepository.*`、`view/patientwidget.*` |
| Part 7 | 患者添加与修改、自定义代理；选做（医生/科室/操作记录） | `view/patientdialog.*`、`view/patientdelegate.*`、`view/doctorwidget.*`、`view/departmentwidget.*`、`view/historywidget.*` |

查看分阶段历史：

```
git log --oneline --decorate
git show part3 --stat
```

## 二、推送到自己的 GitHub

仓库已经初始化并完成 7 次提交，只需换成自己的远程地址：

```
cd HospitalSystem
git remote add origin https://github.com/你的用户名/HospitalSystem.git
git branch -M main
git push -u origin main
git push origin --tags
```

## 三、目录结构

```
HospitalSystem/
├─ HospitalSystem.pro        工程文件
├─ main.cpp                  程序入口、全局样式、数据库连接检查
├─ model/                    数据层（MVC 的 Model）
│   ├─ database.*            连接单例、QSettings 保存配置、自动建表、默认管理员
│   ├─ userrepository.*      登录校验、用户名查重、注册
│   ├─ patientrepository.*   患者增删改查、QSqlQuery 通用查询、过滤条件拼装
│   └─ historyrepository.*   操作日志写入
├─ view/                     界面层（MVC 的 View）
│   ├─ connectiondialog.*    数据库连接设置对话框
│   ├─ loginwidget.*         登录页 + 注册对话框
│   ├─ welcomewidget.*       欢迎页（四个业务入口）
│   ├─ mainwindow.*          主窗口、QStackedWidget 页面切换、代码化工具栏
│   ├─ patientwidget.*       患者管理页（QSqlTableModel + 自定义代理）
│   ├─ patientdelegate.*     自定义代理（性别下拉、日期日历、身高体重数字框、手机号校验）
│   ├─ patientdialog.*       新增/修改患者对话框（必填与格式校验）
│   ├─ doctorwidget.*        医生管理（QSqlRelationalTableModel + 科室外键）
│   ├─ departmentwidget.*    科室管理
│   └─ historywidget.*       操作记录（QSqlQueryModel 联表查询）
└─ db/hospital.sql           建库建表 + 初始数据脚本
```

## 四、运行环境

- Qt 5.12.11（MinGW 7.3.0 32-bit）+ Qt Creator（本机实测环境）
- MySQL 8.0（本机实测 8.0.29，端口 3306）
- 代码同时兼容 Qt 6：`AA_EnableHighDpiScaling` 用 `QT_VERSION_CHECK(6, 0, 0)` 包住，
  其余接口（QRegularExpression、QSqlTableModel、QSqlRelationalTableModel）在 Qt 6.7 下可直接编译。

## 五、QMYSQL 驱动（最容易卡住的一步）

1. 打开 Qt 目录下的 `plugins/sqldrivers`，若没有 `qsqlmysql.dll`，程序会提示“未提供 QMYSQL 驱动”。
2. 本机编译好的 32 位驱动与客户端库：
   - `D:\cyyan\5.12.11\mingw73_32\plugins\sqldrivers\qsqlmysql.dll`
   - `D:\cyyan\5.12.11\mingw73_32\bin\libmysql.dll`
   - 程序 `release` 目录下也放一份 `libmysql.dll`
3. 换机器时把 `qsqlmysql.dll` 与 32 位 `libmysql.dll` 分别放到对应 Qt 的 `plugins/sqldrivers` 和 `bin` 目录即可。

## 六、数据库准备

方式一（Navicat）：连接 MySQL → 右键“运行 SQL 文件” → 选择 `db/hospital.sql` 执行。
脚本会 `DROP DATABASE IF EXISTS hospital` 后重建，内含 5 个科室、4 名医生、6 名患者和默认账号 `admin / 123456`。

方式二（命令行）：

```
mysql -uroot -p123456 < db/hospital.sql
```

表结构：`department`（科室）、`doctor`（医生，科室外键）、`patient`（患者）、`user`（系统用户）、`history`（操作日志）。

## 七、编译与运行

Qt Creator：打开 `HospitalSystem.pro`，选择 `Desktop Qt 5.12.11 MinGW 32-bit` 套件构建运行。

命令行：

```
set PATH=D:\cyyan\5.12.11\mingw73_32\bin;D:\cyyan\Tools\mingw730_32\bin;%PATH%
qmake HospitalSystem.pro
mingw32-make -j4
release\HospitalSystem.exe
```

首次启动若连不上数据库，会弹出“数据库连接设置”对话框：填 127.0.0.1 / 3306 / hospital / root / 123456，
点“测试连接”成功后再“保存并连接”。配置保存在注册表 `HKEY_CURRENT_USER\Software\DGUT\HospitalSystem`。

## 八、功能与实验要求对照

| 实验要求 | 实现位置 |
| --- | --- |
| MVC 分离 | `model/` 数据访问与校验，`view/` 展示与交互 |
| 登录检测（区分查询失败 / 凭据错误） | `UserRepository::login` + `LoginWidget::doLogin` |
| 显示学号姓名 | 工具栏固定标签、窗口标题、状态栏三处 |
| QStackedWidget 多页面切换 | `MainWindow` 六个页面，工具栏“← 返回”只从业务页回欢迎页 |
| 患者列表展示 | `PatientWidget` + `PatientTableModel`（性别/日期/身高体重格式化） |
| 关键字查询（QSqlQuery 通用查询） | `PatientRepository::countByKeyword` + `buildFilter`（姓名/身份证/手机三字段 LIKE） |
| 新增患者（必填校验） | `PatientDialog`（姓名、身份证 15/18 位、手机 11 位、身高体重 > 0） |
| 修改患者 | 复用 `PatientDialog`，`updatePatient`，`numRowsAffected==0` 提示记录已被删除 |
| 删除患者（二次确认） | `PatientWidget::onDeletePatient`，确认框带姓名与身份证号 |
| 自定义代理编辑 | `PatientDelegate`：性别下拉、日期日历、身高体重数字框、手机号正则 |
| 修改后表格刷新 | “保存表格修改”按钮 `submitAll` 后 `select()` 重载并按 ID 定位 |
| 代码化工具栏 | `MainWindow::setupToolbar` 用 QToolBar + QAction + QLabel 构建 |
| 数据库连接失败提示 | `ConnectionDialog::ensureConnection`，失败留在窗口并显示驱动列表 |
| 医生管理（选做） | `DoctorWidget` + `QSqlRelationalTableModel::setRelation` + `QSqlRelationalDelegate` |
| 科室管理（选做） | `DepartmentWidget`，重名检查、仍有医生时禁止删除 |
| 操作记录（选做） | `HistoryWidget`，登录/查询/增删改全部落库 |

## 九、可复现的测试场景

1. 登录：`admin / 1234` → 提示“用户名或密码错误”；`admin / 123456` → 进欢迎页，右上角显示当前用户。
2. 查询边界：输入“何”命中 1 条；输入“张三”表格清空并提示未找到。
3. 增删改一致性：新增“周晓明”→ 7 条；改手机号 → 刷新并选中该行；删除 → 回到 6 条；`history` 有对应日志。
4. 代理编辑：双击“性别”单元格改“女”→ 保存 → 数据库 `SEX=0`。
5. 连接失败：关闭 MySQL 后启动 → 连接对话框显示失败原因；启库后重连成功。
