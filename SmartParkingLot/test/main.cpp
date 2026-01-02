//
//  main.cpp
//  SmartParkingLot
//
//  Created by 张宗煜 on 2026/1/1.
//

#include "../include/ParkingLot.h"
#include "../include/Car.hpp"
#include <iostream>

int main(){
    ParkingLot myLot(10);
    Car car1(1, "轿车");
    Car car2(2, "SUV");
    Car car3(3, "货车");
    std::cout << "停车场总容量: " << myLot.capacity() << std::endl;
    std::cout << "当前可用车位: " << myLot.available() << std::endl;
    
    myLot.enter(car1);
    std::cout << "当前可用车位: " << myLot.available() << std::endl;
    
    myLot.enter(car2);
    std::cout << "当前可用车位: " << myLot.available() << std::endl;
    
    myLot.enter(car3);
    std::cout << "当前可用车位: " << myLot.available() << std::endl;
    
    myLot.leave(car1);
    std::cout << "当前可用车位: " << myLot.available() << std::endl;
    
    myLot.leave(car2);
    std::cout << "当前可用车位: " << myLot.available() << std::endl;
    
    return 0;
}
