#pragma once
#include "CityNetwork.h"
using namespace std;

class NetworkOptimizer
{
public:
    static void buildMinimumSpanningTree(const CityNetwork &network);
};