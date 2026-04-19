#ifndef DEALER_RESOLVER_H
#define DEALER_RESOLVER_H

struct PrintOptions {
    bool push22 = false;
    bool showRowSum = false;
    bool mergeBusted = true;
    bool showAllStates = false;
};

class DealerResolver {
public:
    // 初始化概率数组
    static void init();

    // 计算全部概率
    static void calAll();

    // 软牌停牌点数
    static int softCardStop;

    // 硬牌停牌点数
    static int hardCardStop;

    // p[i][s][j]：从(i,s)到最终j点的概率
    static double p[100][2][100];

    // 计算停牌和爆牌终态
    static void calBustedAndStop();

    // 计算11点及以上硬牌转移
    static void calHardCardOver11();

    // 计算超过21点的软牌转硬牌
    static void calSoftCardOver21();

    // 计算未到停牌点的软牌转移
    static void calSoftCardUnderSoftCardStop();

    // 计算10点及以下硬牌转移
    static void calHardCardUnder11();

    static void printTable(const PrintOptions& options);

    static void calAllAndPrint();
};

#endif // DEALER_RESOLVER_H