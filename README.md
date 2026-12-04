# Part 3　主窗口与页面切换

QStackedWidget 切页面，工具栏用代码加。

东莞理工学院 计算机科学与技术学院　Qt 应用程序开发　实验三

开发者：林家威　学号：2024414300111

本工程实现实验文档要求的“医院诊疗系统用户信息管理”，采用 MVC 分层，数据层用 Qt SQL 模块，
界面层用 QStackedWidget + TableView / Model 架构，数据库为 MySQL。

## 一、工程按 7 个部分提交

仓库按实验步骤拆成 7 个阶段，每个阶段对应一个提交和同名标签（tag），可以直接对应实验报告的
“实验步骤及结果”：

| 部分 | 提交内容 | 主要文件 |
| --- | --- | --- |
| Part 1 | 数据库设计（Navicat 建库建表 + 初始数据） | `db/hospital.sql` |
| Part 2 | 初步 UI：登录页骨架 | `main.cpp`、`view/loginwidget.*` |
| Part 3 | 界面切换：QStackedWidget + 代码化工具栏 | `view/mainwindow.*`、`view/welcomewidget.*` |
| Part 4 | 添加数据库支持：连接单例 + 连接设置对话框 | `model/database.*`、`view/connectiondialog.*` |
| Part 5 | 登录控制：凭据校验、注册、当前用户 | `model/userrepository.*`、`view/loginwidget.*` |
| Part 6 | 患者列表显示、查询、删除 | `model/patientrepository.*`、`view/patientwidget.*` |
| Part 7 | 患者添加与修改、自定义代理，选做（医生/科室/操作记录） | `view/patientdialog.*`、`view/patientdelegate.*`、`view/doctorwidget.*`、`view/departmentwidget.*`、`view/historywidget.*` |

查看分阶段历史：

```
git log --oneline --decorate
git show part3 --stat
```

## 二、推送到自己的 GitHub

仓库已经初始化并已完成 7 次提交，只需要换成自己的远程地址：

```
cd HospitalSystem
git remote add origin https://github.com/你的用户名/HospitalSystem.git
git branch -M main
git push -u origin main
git push origin --tags
```

## 三、目录结构（最终形态）

```
HospitalSystem/
├─ HospitalSystem.pro        工程文件
├─ main.cpp                  程序入口、全局样式、数据库连接检查
├─ model/                    数据层
│   ├─ database.*            连接单例、配置保存、自动建表、默认管理员
│   ├─ userrepository.*      登录校验、用户名查重、注册
│   ├─ patientrepository.*   患者增删改查、QSqlQuery 通用查询、过滤条件拼装
│   └─ historyrepository.*   操作日志写入
├─ view/                     界面层
│   ├─ connectiondialog.*    数据库连接设置对话框
│   ├─ loginwidget.*         登录页 + 注册对话框
│   ├─ welcomewidget.*       欢迎页（四个业务入口）
│   ├─ mainwindow.*          主窗口、QStackedWidget、代码化工具栏
│   ├─ patientwidget.*       患者管理页（QSqlTableModel + 自定义代理）
│   ├─ patientdelegate.*     自定义代理（性别下拉、日期日历、身高体重数字框、手机号校验）
│   ├─ patientdialog.*       新增/修改患者对话框
│   ├─ doctorwidget.*        医生管理（QSqlRelationalTableModel 科室外键）
│   ├─ departmentwidget.*    科室管理
│   └─ historywidget.*       操作记录
└─ db/hospital.sql           建库建表 + 初始数据
```
