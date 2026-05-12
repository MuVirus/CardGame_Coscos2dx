# CardGame_Coscos2dx

这是一个基于 Cocos2d-x 3.17 开发的纸牌游戏示例项目。项目采用 MVC（Model-View-Controller）架构模式，展示了如何使用 Cocos2d-x 引擎开发一个简单的纸牌游戏。

## 目录
1. [项目介绍](#项目介绍)
2. [环境配置](#环境配置)
3. [项目结构](#项目结构)
4. [功能实现](#功能实现)
5. [扩展性](#扩展性)
6. [架构展示](#架构展示)

## 项目介绍
此项目使用Cocos2dx游戏引擎进行开发了一个卡牌关卡示例Demo，使用到的架构为MVC。

## 环境配置
这里以作者环境为主
- Cocos2dx-3.17
- CMake 4.12
- python2（作者这里使用的是miniconda配置的python2，避免全局污染）
- Visual Studio 2022


## 项目结构
项目主要目录和文件如下：
- **Classes**：为本项目所有的源代码
  - **Commands**：用于快捷命令，可以链式调用（本项目没用到）
  - **Common**：通用的，比如Singleton
  - **Config**：配置信息，比如图片路径、ZOrder渲染层级
  - **Controllers**：配置器，用于逻辑判断，动作控制
  - **Managers**：管理层，这里用于回调管理
  - **Models**：模型层：主要存放数据，不与其他层耦合
  - **Views**：视图层：
- **Resources**：包含卡牌图片资源
- **proj.win32**：Window环境下Visual Studio编译环境

## 功能实现
- **回退功能**：让玩家可以回退思考其他方法通关，使用了UndoRecord、UndoManager实现。
- **卡牌槽**：使用了卡牌槽就可以在牌桌上快捷固定好位置，可以很好的配置槽的起始位置pos(x, y)、卡牌之间的间隙gap、旋转角度angle。

## 拓展性
- **背景视图类**：添加了背景视图类，可以为之后不同的关卡轻松添加不同的背景样式。
- **Command基类**：添加了命令模式基类，为之后快速添加执行命令留好接口。
- **ZoneView类**：添加了针对于CardView卡牌视图堆的类，该项目没有用到，若之后项目代码量变大，可以使用该类给替换。

## 架构展示

简化类许多功能，用于展示

![image](./image/1.png)
![image](./image/2.png)
![image](./image/3.png)