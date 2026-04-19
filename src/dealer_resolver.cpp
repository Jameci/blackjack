#include "basic_config.h"
#include "dealer_resolver.h"
#include <cstring>
#include <string>
#include <iostream>
#include <iomanip>
#include <algorithm>

int DealerResolver::softCardStop = 17;
int DealerResolver::hardCardStop = 17;
double DealerResolver::p[100][2][100] = {};

void DealerResolver::init() {
    hardCardStop = hardCardStop;
    softCardStop = softCardStop;
    memset(p, 0, sizeof(p));
}

/*
    1.停牌 + 爆牌的情况
*/
void DealerResolver::calBustedAndStop() {
    // 硬牌爆牌和停牌点数，位于停牌点和停牌点+10以下
    int isSoftCard = 0;
    for(int cardPoint = hardCardStop; cardPoint < hardCardStop + 10; ++cardPoint) p[cardPoint][isSoftCard][cardPoint] = 1.0;

    // 软牌停牌，由于软牌爆牌并不是真正的爆牌，可以转换为硬牌继续要牌，所以只计算软牌停牌的情况
    isSoftCard = 1;
    for(int cardPoint = softCardStop; cardPoint < 22; ++cardPoint) p[cardPoint][isSoftCard][cardPoint] = 1.0;
}

/*
    2.11点及以上的硬牌
*/ 
void DealerResolver::calHardCardOver11() {
    int isSoftCard = 0;
    // 当前点数大于等于11，但不能超过硬牌停牌点才能继续要牌，并且不至于要了牌转为软牌
    for(int cardPoint = hardCardStop - 1; cardPoint >= 11; --cardPoint) {
        // 最终点数从硬牌停牌点开始算，一直到停牌点+10
        for(int finalPoint = hardCardStop; finalPoint < hardCardStop + 10; ++finalPoint) {
            // 遍历下一张牌，由于已经是超过11点的硬牌，再来A也只能当1
            for(int nextCard = 1; nextCard < 11; ++nextCard) {
                int nextPoint = cardPoint + nextCard;
                p[cardPoint][isSoftCard][finalPoint] += p[nextPoint][isSoftCard][finalPoint] * pOfNextCard[nextCard];
            }
        }
    }
}

/*
    3.超过21点的软牌
*/
void DealerResolver::calSoftCardOver21() {
    int isSoftCard = 1;
    // 软牌超过21点的情况，最大也只能是软牌停牌点-1再要得一张10
    for(int cardPoint = 22; cardPoint < softCardStop + 10; ++cardPoint) {
        // 超过21点的软牌强制转为硬牌，因此最终情况和硬牌的最终情况保持一致，转为硬牌的方式是点数-10，直接赋值即可
        for(int finalPoint = hardCardStop; finalPoint < hardCardStop + 10; ++finalPoint) {
            int nextIsSoftCard = 0;
            p[cardPoint][isSoftCard][finalPoint] = p[cardPoint - 10][nextIsSoftCard][finalPoint];
        }
    }
}

/*
    4.未超过停牌点的软牌
*/
void DealerResolver::calSoftCardUnderSoftCardStop() {
    int isSoftCard = 1;
    // 最小的软牌是单张A，即11
    for(int cardPoint = softCardStop - 1; cardPoint >= 11; --cardPoint) {
        // 不同于硬牌只能停在硬牌停牌点，若软牌停牌点更小，软牌有更宽松的最终范围
        int minFinalPoint = (softCardStop > hardCardStop ? hardCardStop : softCardStop);
        // 软牌最终点数的上限和硬牌最终点数的上限一致，因为一旦突破21，软牌将变为硬牌，此时软牌停牌点数计算出的上限不起作用
        for(int finalPoint = minFinalPoint; finalPoint < hardCardStop + 10; ++finalPoint) {
            // 遍历下一张牌，由于已经是软牌，再来A也只能当1
            for(int nextCard = 1; nextCard < 11; ++nextCard) {
                int nextPoint = cardPoint + nextCard;
                p[cardPoint][isSoftCard][finalPoint] += p[nextPoint][isSoftCard][finalPoint] * pOfNextCard[nextCard];
            }
        }
    }
}

/*
    5.未超过11点的硬牌
*/
void DealerResolver::calHardCardUnder11() {
    int isSoftCard = 0;
    // 最小的硬牌是单张2
    for(int cardPoint = 10; cardPoint >= 2; --cardPoint) {
        // 不同于硬牌只能停在硬牌停牌点，若软牌停牌点更小，软牌有更宽松的最终范围
        int minFinalPoint = (softCardStop > hardCardStop ? hardCardStop : softCardStop);
        // 软牌最终点数的上限和硬牌最终点数的上限一致，因为一旦突破21，软牌将变为硬牌，此时软牌停牌点数计算出的上限不起作用
        for(int finalPoint = minFinalPoint; finalPoint < hardCardStop + 10; ++finalPoint) {
            // 遍历下一张牌，由于点数小于11，下一张A要特殊处理
            for(int nextCard = 2; nextCard < 11; ++nextCard) {
                int nextPoint = cardPoint + nextCard;
                p[cardPoint][isSoftCard][finalPoint] += p[nextPoint][isSoftCard][finalPoint] * pOfNextCard[nextCard];
            }
            // 下一张牌是A，升级为软牌
            int nextPoint = cardPoint + 11;
            int nextIsSoftCard = 1;
            p[cardPoint][isSoftCard][finalPoint]+= p[nextPoint][nextIsSoftCard][finalPoint] * pOfNextCard[1];
        }
    }
}

/* 
    计算全部概率数组
    1.先算规则中规定停牌和爆牌的情况
    2.算11点以上的硬牌转换的概率
    3.将超过21点的软牌组合重新当做2中的硬牌情况
    4.利用2和3中的结果，计算软12以上的软牌转换概率
    5.最后利用1-4中的概率计算11点以下的牌型
*/
void DealerResolver::calAll() {
    calBustedAndStop();
    calHardCardOver11();
    calSoftCardOver21();
    calSoftCardUnderSoftCardStop();
    calHardCardUnder11();
}

void DealerResolver::printTable(const PrintOptions& options) {
    int minFinalPoint = std::min(hardCardStop, softCardStop);
    int maxNormalFinalPoint = options.push22 ? 22 : 21;
    int maxStoredFinalPoint = hardCardStop + 9;

    // 打印表头
    std::cout << std::setw(8) << "state";

    if (options.mergeBusted) {
        for (int finalPoint = minFinalPoint; finalPoint <= maxNormalFinalPoint; ++finalPoint) {
            std::cout << std::setw(10) << finalPoint;
        }
        std::cout << std::setw(10) << "busted";
    } else {
        for (int finalPoint = minFinalPoint; finalPoint <= maxStoredFinalPoint; ++finalPoint) {
            std::cout << std::setw(10) << finalPoint;
        }
    }

    if (options.showRowSum) {
        std::cout << std::setw(10) << "sum";
    }

    std::cout << '\n';

    auto printOneRow = [&](int cardPoint, int isSoftCard) {
        std::string rowName = (isSoftCard ? "S" : "H") + std::to_string(cardPoint);
        std::cout << std::setw(8) << rowName;

        double rowSum = 0.0;

        if (options.mergeBusted) {
            for (int finalPoint = minFinalPoint; finalPoint <= maxNormalFinalPoint; ++finalPoint) {
                double prob = p[cardPoint][isSoftCard][finalPoint];
                rowSum += prob;
                std::cout << std::setw(10) << prob;
            }

            double bustedProb = 0.0;
            for (int finalPoint = maxNormalFinalPoint + 1; finalPoint <= maxStoredFinalPoint; ++finalPoint) {
                bustedProb += p[cardPoint][isSoftCard][finalPoint];
            }
            rowSum += bustedProb;
            std::cout << std::setw(10) << bustedProb;
        } else {
            for (int finalPoint = minFinalPoint; finalPoint <= maxStoredFinalPoint; ++finalPoint) {
                double prob = p[cardPoint][isSoftCard][finalPoint];
                rowSum += prob;
                std::cout << std::setw(10) << prob;
            }
        }

        if (options.showRowSum) {
            std::cout << std::setw(10) << rowSum;
        }

        std::cout << '\n';
    };

    // 打印行
    if (!options.showAllStates) {
        for (int point = 2; point <= 10; ++point) {
            printOneRow(point, 0);
        }
        printOneRow(11, 1); // 单张A
    } else {
        for (int point = 2; point < hardCardStop; ++point) {
            printOneRow(point, 0);
        }
        for (int point = 12; point < softCardStop; ++point) {
            printOneRow(point, 1);
        }
    }
}

void DealerResolver::calAllAndPrint() {
    DealerResolver::init();
    DealerResolver::calAll();
    PrintOptions option;
    // option.mergeBusted = false;
    // option.showRowSum = true;
    DealerResolver::printTable(option);
}