#include "main.h"
#include "robot.hpp"
#include "routines.hpp"
#include "field_coordinates.hpp"
#include <cmath>
#include <algorithm>

// 机器人定位参考点距抓取目标多近时开始收夹子；单位英寸，按实测调整。
constexpr float clampTriggerDistance = 6.0f;

const int FLIPTIME = 580; //ms
const int LIFTUPSPEED = 127;
const int LIFTDOWNSPEED = -107;

const int INTAKEINSPEED = 127;
const int INTAKEOUTSPEED = -20;

const float MARGIN = 8.5f;

char StartPoint = 'R'; // L --left / R --right / U --up / B --bottom

constexpr double LIFT_LOW = 187.0;
constexpr double LIFT_MID = 277.0;
constexpr double LIFT_HIGH = 371.0;
constexpr double LIFT_TOP = 600.0;

const float LIFTERROR = 5.0f;

void stopMechanism(){
    IntakeMotorLeft.move(0);
    IntakeMotorRight.move(0);
    ToggleMotor.move(0);
    LiftMotorLeft.move(0);
    LiftMotorRight.move(0);
}
void move(int front,int turn, int sec){
    chassis.arcade(front, turn);
    pros::delay(sec);
    chassis.arcade(0, 0);
}
void toggleFlip(){
    ToggleMotor.move(127);
    //LiftMotorLeft.move(40);
    //LiftMotorRight.move(40);
    pros::delay(FLIPTIME);
    ToggleMotor.move(0);
}
void liftUp(int T){
    stopMechanism();
    int startLift = pros::millis();
    while(pros::millis() - startLift < T){
        LiftMotorLeft.move(LIFTUPSPEED);
        LiftMotorRight.move(LIFTUPSPEED);
    }
    stopMechanism();
}

void liftUp_encoder(double target, int rpm, int waitT = 2000){ // max rpm = 200
    LiftMotorLeft.move_absolute(target,std::min(rpm,200));
    LiftMotorRight.move_absolute(target,std::min(rpm,200));
    int starttime = pros::millis();
    while(
        abs(LiftMotorLeft.get_position() - target) >= LIFTERROR ||
        abs(LiftMotorRight.get_position() - target) >= LIFTERROR
    ){
        if(pros::millis() - starttime >= waitT){
            break;
        }
        pros::delay(10);
    }
}
void liftDown(int T){
    stopMechanism();
    int startLift = pros::millis();
    while(pros::millis() - startLift < T){
        LiftMotorLeft.move(LIFTDOWNSPEED);
        LiftMotorRight.move(LIFTDOWNSPEED);
    }
    stopMechanism();
}
void score(int T){

    stopMechanism();
    liftDown(300);

    ClampMotor.move(-127);
    LiftMotorLeft.move(LIFTDOWNSPEED);
    LiftMotorRight.move(LIFTDOWNSPEED);
    pros::delay(500);

    move(-127,0,200);

    LiftMotorLeft.move(0);
    LiftMotorRight.move(0);
    //stopMechanism();
}

void TimeBased(){
    chassis.setPose(0,0,0); 
    move(100,0,50);
    liftUp(30);

    pros::delay(100);

    //chassis.moveToPoint(20,0, 4000, {.maxSpeed = 60}, false);

    //score();
    
    IntakeMotorLeft.move(INTAKEINSPEED);
    IntakeMotorRight.move(INTAKEINSPEED);
    pros::delay(100);
    stopMechanism();

    toggleFlip();
    pros::delay(50);
    
    
    move(127,0,195);
    pros::delay(75);

    chassis.turnToHeading(90,1500,{}, false);
    pros::delay(75);

    move(120,0,180);
    pros::delay(75);
    
    score(75);
    pros::delay(75);

    
    /*
    move(-127,0,160);
    pros::delay(150);

    chassis.turnToHeading(45,1500,{}, false);
    pros::delay(75);

    ClampMotor.move(127);
    LiftMotorLeft.move(LIFTDOWNSPEED);
    LiftMotorRight.move(LIFTDOWNSPEED);
    IntakeMotorLeft.move(INTAKEINSPEED);
    IntakeMotorRight.move(INTAKEINSPEED);
    pros::delay(200);

    move(120,0,340);
    pros::delay(50);

    move(61,0,1000);
    pros::delay(50);

    //move(127,0,100);
    //pros::delay(50);

    chassis.turnToHeading(180,1500,{}, false);
    liftUp(200);
    pros::delay(50);

    move(100,0,200);
    pros::delay(50);
    
    score(125);
    pros::delay(50);

    move(-127,0,180);
    pros::delay(200);

    chassis.turnToHeading(135,1500,{}, false);
    pros::delay(50);
    
    ClampMotor.move(127);
    LiftMotorLeft.move(LIFTDOWNSPEED);
    LiftMotorRight.move(LIFTDOWNSPEED);
    IntakeMotorLeft.move(INTAKEINSPEED);
    IntakeMotorRight.move(INTAKEINSPEED);
    pros::delay(200);

    move(120,0,300);
    pros::delay(100);

    move(57,0,1000);
    pros::delay(50);
    liftUp(300);
    pros::delay(75);

    
    chassis.turnToHeading(-90,1500,{}, false);
    pros::delay(75);

    move(100,0,250);
    pros::delay(100);
    
    score(170);
    pros::delay(100);
    


    */

    /*
    chassis.turnToHeading(0,1500,{}, false);

    ClampMotor.move(127);
    LiftMotorLeft.move(LIFTDOWNSPEED);
    LiftMotorRight.move(LIFTDOWNSPEED);
    IntakeMotorLeft.move(INTAKEINSPEED);
    IntakeMotorRight.move(INTAKEINSPEED);
    pros::delay(250);

    move(107,0,200);
    pros::delay(200);

    move(57,0,530);
    pros::delay(150);

    LiftMotorLeft.move(LIFTUPSPEED);
    LiftMotorRight.move(LIFTUPSPEED);
    move(-107,0,250);
    stopMechanism();
    pros::delay(250);

    chassis.turnToHeading(-90,1500,{}, false);
    pros::delay(100);

    move(100,0,200);
    pros::delay(100);
    
    score();
    pros::delay(100);
    */

    /*
    move(-127,0,100);
    chassis.turnToHeading(-90,1500,{}, false);

    IntakeMotorLeft.move(INTAKEINSPEED);
    IntakeMotorRight.move(INTAKEINSPEED);
    ClampMotor.move(-127);
    move(60,0,200);
    stopMechanism();
    */

    //getPin();

}

void CoordinateBased(){
    switch(StartPoint){
        case 'L':
            chassis.setPose(leftStartPoint.x, leftStartPoint.y, 90);
            break;
        case 'R':
            chassis.setPose(rightStartPoint.x, rightStartPoint.y, -90);
            break;
        case 'U':
            chassis.setPose(topStartPoint.x, topStartPoint.y, 180);
            break;
        case 'B':
            chassis.setPose(bottomStartPoint.x, bottomStartPoint.y, 0);
            break;
    }

    move(100,0,50);
    liftUp(30);

    pros::delay(50);
    
    IntakeMotorLeft.move(INTAKEINSPEED);
    IntakeMotorRight.move(INTAKEINSPEED);
    //pros::delay(50);
    stopMechanism();

    toggleFlip();
    pros::delay(50);

    chassis.moveToPoint(117.3,70.2,1500,{},false);
    pros::delay(50);

    chassis.turnToHeading(0, 2000, {.maxSpeed = 90}, false);
    //pros::delay(50);

    liftUp(100);
    pros::delay(50);

    //chassis.setPose(117.3,70.2,0);
    auto pose = chassis.getPose();
    chassis.moveToPoint(pose.x,blueGoalRight.y - MARGIN,1000,{},false);
    pros::delay(50);

    score(0);
    pros::delay(50);

    chassis.moveToPoint(117.3,70.2,1000,{.forwards=false},false);
    pros::delay(50);

    LiftMotorLeft.move(LIFTDOWNSPEED);
    LiftMotorRight.move(LIFTDOWNSPEED);
    IntakeMotorLeft.move(INTAKEINSPEED);
    IntakeMotorRight.move(INTAKEINSPEED);
    ClampMotor.move(-127);

    // true：底盘在后台移动，下面的代码可以同时检查坐标、控制夹子。
    chassis.moveToPose(YYRightTopCenter.x,YYRightTopCenter.y,-45,1750,{},true);
    bool clampClosed = false;
    while (chassis.isInMotion()) {
        const auto pose = chassis.getPose();
        const float distanceToPickup = std::hypot(
            YYRightTopCenter.x - pose.x, YYRightTopCenter.y - pose.y);
        if (!clampClosed && distanceToPickup <= clampTriggerDistance) {
            ClampMotor.move(127);
            clampClosed = true; // 已发送收夹指令，不代表夹子已经合拢。
        }
        pros::delay(10); 
    }
    std::cout<<clampClosed<<std::endl;
    ClampMotor.move(127);
    // 夹子已在接近目标时启动，继续保留原来的合拢等待。
    pros::delay(50);

    //liftUp(200);
    liftUp_encoder(LIFT_LOW,150);
    pros::delay(50);
    chassis.turnToHeading(90, 2000, {.maxSpeed = 90}, false);
    //chassis.setPose(YYRightTopCenter.x,YYRightTopCenter.y,90);
    pros::delay(50);

    chassis.moveToPoint(blueGoalRight.x - MARGIN - 1.0,blueGoalRight.y,1000,{},false);

    score(100);
    pros::delay(50);

    chassis.moveToPoint(YYRightTopCenter.x - 5.0,YYRightTopCenter.y,1500,{.forwards=false},false);
    pros::delay(50);

    ClampMotor.move(-127);
    LiftMotorLeft.move(LIFTDOWNSPEED);
    LiftMotorRight.move(LIFTDOWNSPEED);
    IntakeMotorLeft.move(INTAKEINSPEED);
    IntakeMotorRight.move(INTAKEINSPEED);
    pros::delay(50);

    //chassis.moveToPose(YYRightTop.x,YYRightTop.y,45,2000,{},true);
    chassis.turnToHeading(45,2000,{.maxSpeed = 90}, false);
    pros::delay(50);
    chassis.moveToPoint(YYRightTop.x,YYRightTop.y,2000,{},true);
    clampClosed = false;    
    while (chassis.isInMotion()) {
        const auto pose = chassis.getPose();
        const float distanceToPickup = std::hypot(
            YYRightTop.x - pose.x, YYRightTop.y - pose.y);
        if (!clampClosed && distanceToPickup <= clampTriggerDistance) {
            ClampMotor.move(127);
            clampClosed = true; // 已发送收夹指令，不代表夹子已经合拢。
        }
        pros::delay(10); 
    }
    std::cout<<clampClosed<<std::endl;
    ClampMotor.move(127);
    pros::delay(100);

    liftUp_encoder(LIFT_MID,150);
    pros::delay(50);
    chassis.turnToHeading(180, 2000, {.maxSpeed = 90}, false);
    pros::delay(50);

    chassis.moveToPoint(blueGoalRight.x,blueGoalRight.y + MARGIN + 3.5,1000,{},false);

    score(100);
    pros::delay(50);
}

void PIDTest(){
    chassis.setPose(0, 0, 0);
    //chassis.turnToHeading(90, 3000, {.maxSpeed = 127}, false);
    //chassis.moveToPoint(0, 24, 4000, {.maxSpeed = 127}, false);

    for(int i=0;i<4;i++){
        chassis.turnToHeading(90 + i * 90, 3000, {.maxSpeed = 127}, false);
        pros::delay(2000);
    }
    

}
void runAutonomous(){
    pros::lcd::set_text(1, "Autonomous: no routine selected");
    // 完成硬件配置和调参后，把自动动作写在这里。
    // 坐标用英寸，角度用度，超时用毫秒。
    // 最后的 false 表示等待动作结束或超时，再执行下一行。
    // chassis.setPose(0, 0, 0);
    // chassis.moveToPoint(0, 12, 2000, {}, false);
    // chassis.turnToHeading(90, 1500, {}, false);

    CoordinateBased();
    //PIDTest();
}
