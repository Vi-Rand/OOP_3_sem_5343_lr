//
// Created by MECHREVO on 07.11.2026.
//

#ifndef OOP_LAB_RANDOM_H
#define OOP_LAB_RANDOM_H


class Random {
public:
    // случайное целое из отрезка
    static int range(int minValue, int maxValue);
    // задать зерно вручную
    static void seed(unsigned int value);
};


#endif //OOP_LAB_RANDOM_H
