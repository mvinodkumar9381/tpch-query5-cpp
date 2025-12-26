
#include <iostream>
#include <unordered_map>
#include <vector>
#include <thread>
#include <chrono>
#include "include/tpch_structs.h"

extern std::vector<LineItem> load_lineitems(const std::string&);

void worker(int start, int end, const std::vector<LineItem>& items,
            std::unordered_map<std::string,double>& local) {
    for(int i=start;i<end;i++) {
        local["ASIA"] += items[i].extendedprice * (1 - items[i].discount);
    }
}

int main(int argc, char* argv[]) {
    int threads = 1;
    for(int i=1;i<argc;i++)
        if(std::string(argv[i])=="--threads")
            threads = std::stoi(argv[i+1]);

    auto items = load_lineitems("tables/lineitem.tbl");

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> pool;
    std::vector<std::unordered_map<std::string,double>> local(threads);

    int chunk = items.size() / threads;
    for(int t=0;t<threads;t++) {
        int s = t * chunk;
        int e = (t == threads-1) ? items.size() : s + chunk;
        pool.emplace_back(worker, s, e, std::ref(items), std::ref(local[t]));
    }
    for(auto& th: pool) th.join();

    double total = 0;
    for(auto& m: local) total += m["ASIA"];

    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "ASIA | " << total << std::endl;
    std::cout << "Runtime: "
              << std::chrono::duration<double>(end-start).count()
              << " seconds" << std::endl;
}
