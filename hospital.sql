-- ============================================================
-- 医院诊疗系统 实验3 数据库脚本
-- 环境：MySQL 5.7 / 8.0，字符集 utf8mb4
-- 用法：Navicat 连接 MySQL 后，右键“运行 SQL 文件”，或在命令行执行
--       mysql -u root -p < hospital.sql
-- ============================================================

DROP DATABASE IF EXISTS `hospital`;
CREATE DATABASE `hospital` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE `hospital`;

-- ------------------------------------------------------------
-- 科室表
-- ------------------------------------------------------------
CREATE TABLE `department` (
  `ID`   VARCHAR(40) NOT NULL COMMENT '科室编号',
  `NAME` VARCHAR(50) NOT NULL COMMENT '科室名称',
  PRIMARY KEY (`ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='科室信息';

-- ------------------------------------------------------------
-- 医生表（DEPARTMENT_ID 外键关联科室）
-- ------------------------------------------------------------
CREATE TABLE `doctor` (
  `ID`            VARCHAR(40) NOT NULL,
  `EMPLOYEE_NO`   VARCHAR(20) NOT NULL COMMENT '工号',
  `NAME`          VARCHAR(30) NOT NULL COMMENT '姓名',
  `DEPARTMENT_ID` VARCHAR(40) NULL COMMENT '所属科室',
  PRIMARY KEY (`ID`),
  UNIQUE KEY `UK_DOCTOR_NO` (`EMPLOYEE_NO`),
  KEY `FK_DOCTOR_DEPARTMENT` (`DEPARTMENT_ID`),
  CONSTRAINT `FK_DOCTOR_DEPARTMENT` FOREIGN KEY (`DEPARTMENT_ID`)
    REFERENCES `department` (`ID`) ON DELETE SET NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='医生信息';

-- ------------------------------------------------------------
-- 患者表
-- ------------------------------------------------------------
CREATE TABLE `patient` (
  `ID`               VARCHAR(40) NOT NULL,
  `ID_CARD`          VARCHAR(20) NOT NULL COMMENT '身份证号',
  `NAME`             VARCHAR(30) NOT NULL COMMENT '姓名',
  `SEX`              TINYINT NOT NULL DEFAULT 1 COMMENT '1男 0女',
  `DOB`              DATE NULL COMMENT '出生日期',
  `HEIGHT`           DECIMAL(5,1) NULL COMMENT '身高cm',
  `WEIGHT`           DECIMAL(5,1) NULL COMMENT '体重kg',
  `MOBILEPHONE`      VARCHAR(20) NULL COMMENT '手机号',
  `AGE`              INT NULL COMMENT '年龄',
  `CREATEDTIMESTAMP` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '建档时间',
  PRIMARY KEY (`ID`),
  UNIQUE KEY `UK_PATIENT_IDCARD` (`ID_CARD`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='患者信息';

-- ------------------------------------------------------------
-- 用户表（登录）
-- ------------------------------------------------------------
CREATE TABLE `user` (
  `ID`       VARCHAR(40) NOT NULL,
  `FULLNAME` VARCHAR(30) NOT NULL,
  `USERNAME` VARCHAR(30) NOT NULL,
  `PASSWORD` VARCHAR(64) NOT NULL,
  PRIMARY KEY (`ID`),
  UNIQUE KEY `UK_USER_NAME` (`USERNAME`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='系统用户';

-- ------------------------------------------------------------
-- 操作记录表
-- ------------------------------------------------------------
CREATE TABLE `history` (
  `ID`        VARCHAR(40) NOT NULL,
  `USER_ID`   VARCHAR(40) NULL,
  `EVENT`     VARCHAR(200) NOT NULL,
  `TIMESTAMP` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`ID`),
  KEY `FK_HISTORY_USER` (`USER_ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='操作记录';

-- ------------------------------------------------------------
-- 初始数据
-- ------------------------------------------------------------
INSERT INTO `user` (`ID`, `FULLNAME`, `USERNAME`, `PASSWORD`) VALUES
('USR-0001', '系统管理员', 'admin', '123456');

INSERT INTO `department` (`ID`, `NAME`) VALUES
('DEP-001', '内科'),
('DEP-002', '外科'),
('DEP-003', '儿科'),
('DEP-004', '骨科'),
('DEP-005', '急诊科');

INSERT INTO `doctor` (`ID`, `EMPLOYEE_NO`, `NAME`, `DEPARTMENT_ID`) VALUES
('DOC-001', 'D1001', '王建国', 'DEP-001'),
('DOC-002', 'D1002', '李慧敏', 'DEP-003'),
('DOC-003', 'D1003', '张伟',   'DEP-002'),
('DOC-004', 'D1004', '陈晓东', 'DEP-004');

INSERT INTO `patient`
(`ID`, `ID_CARD`, `NAME`, `SEX`, `DOB`, `HEIGHT`, `WEIGHT`, `MOBILEPHONE`, `AGE`) VALUES
('PAT-0001', '441900199005121234', '刘志强', 1, '1990-05-12', 172.0, 68.5, '13800138001', 36),
('PAT-0002', '441900198811203426', '何美玲', 0, '1988-11-20', 160.0, 52.0, '13900139002', 38),
('PAT-0003', '441900200203074512', '黄子轩', 1, '2002-03-07', 178.0, 72.0, '13700137003', 24),
('PAT-0004', '441900199707186781', '梁婉婷', 0, '1997-07-18', 165.5, 55.5, '13600136004', 29),
('PAT-0005', '441900196504239032', '吴国平', 1, '1965-04-23', 170.0, 74.0, '13500135005', 61),
('PAT-0006', '441900200512018765', '曾小雨', 0, '2005-12-01', 158.0, 49.0, '13400134006', 20);

-- 完整表结构核对
SELECT TABLE_NAME, COLUMN_NAME, DATA_TYPE, CHARACTER_MAXIMUM_LENGTH
FROM information_schema.COLUMNS
WHERE TABLE_SCHEMA = 'hospital'
ORDER BY TABLE_NAME, ORDINAL_POSITION;
