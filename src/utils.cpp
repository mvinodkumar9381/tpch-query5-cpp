
#include <fstream>
#include <sstream>
#include <vector>
#include "../include/tpch_structs.h"

std::vector<LineItem> load_lineitems(const std::string& path) {
    std::ifstream file(path);
    std::vector<LineItem> data;
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        LineItem l;
        std::string tmp;
        std::getline(ss, tmp, '|'); l.orderkey = std::stoi(tmp);
        std::getline(ss, tmp, '|'); l.suppkey = std::stoi(tmp);
        for(int i=0;i<2;i++) std::getline(ss,tmp,'|');
        std::getline(ss, tmp, '|'); l.extendedprice = std::stod(tmp);
        std::getline(ss, tmp, '|'); l.discount = std::stod(tmp);
        data.push_back(l);
    }
    return data;
}
