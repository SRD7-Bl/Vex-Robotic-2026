//这个文件放配置、端口、齿轮盒
#pragma once

#include "api.h"
#include <cstdint>
#include <initializer_list>


//所有的port参数放一起
// 电机数量按实际填写；负端口表示反转。
inline constexpr std::initializer_list<std::int8_t> leftMotorPorts{-17, -18, 19}; // 17 18 -19
inline constexpr std::initializer_list<std::int8_t> rightMotorPorts{-1, 2, 20};
inline constexpr std::uint8_t imuPort = 10;
inline constexpr std::int8_t verticalRotationPort = -16;
inline constexpr std::int8_t horizontalRotationPort = -3;

inline constexpr std::int8_t liftMotorLeftPort = 14;
inline constexpr std::int8_t liftMotorRightPort = -21;
inline constexpr std::int8_t intakeMotorLeftPort = -7;
inline constexpr std::int8_t intakeMotorRightPort = 6;
inline constexpr std::int8_t clampMotorPort = -8;
inline constexpr std::int8_t toggleMotorPort = 15; //15


// 完成底盘参数配置后才能运行。
// 与上面的端口顺序一一对应：19、1 号为绿色，其余为蓝色。
// 底盘齿轮盒
inline constexpr std::initializer_list<pros::MotorGearset> leftMotorGearsets{
    pros::MotorGearset::blue, pros::MotorGearset::blue, pros::MotorGearset::green};
inline constexpr std::initializer_list<pros::MotorGearset> rightMotorGearsets{
    pros::MotorGearset::green, pros::MotorGearset::blue, pros::MotorGearset::blue};

//其他结构的统一绿马达齿轮盒
inline constexpr auto MechanismGearset = pros::MotorGearset::green;

// 沿用去年“一纵一横 Rotation 追踪轮 + IMU”的结构。
inline constexpr float trackingWheelDiameter = 2; // 英寸
inline constexpr float verticalOffset = -3.06;        // 英寸，带正负号 -2.45
inline constexpr float horizontalOffset = -0.66;      // 英寸，带正负号 0

inline constexpr float trackWidth = 13;         // 左右驱动轮中心间距，英寸
inline constexpr float driveWheelDiameter = 2.5; // 英寸；采用对应轮型的实际直径
inline constexpr float driveWheelRpm = 450;      // 传动后轮子的转速，不是电机转速
// 绿色/蓝色混用时，需确认各自的外部传动比后再填写共同的轮速。
inline constexpr float horizontalDrift = 2;    // 去年参考值，需要重新调试

inline constexpr int driverPeriodMs = 10;     // 沿用去年手柄更新周期
inline constexpr int screenPeriodMs = 50;
inline constexpr std::uint32_t controllerDisplayPeriodMs = 100; // 每次更新一行

/*
length 15.2
width 15
*/
