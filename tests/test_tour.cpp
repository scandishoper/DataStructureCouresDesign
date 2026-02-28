#include <cassert>
#include <iostream>
#include <set>
#include "graph.h"

void test_greedy_tour_simple() {
    Graph graph;
    // 创建简单图：1 -- 2 -- 3
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 2.0, 0.0);
    
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    
    auto result = graph.greedyTour(1, 0);
    
    // 验证起点
    assert(result.start == 1);
    
    // 验证访问了所有城市
    assert(result.route.size() >= 3);
    
    // 验证路由从1开始
    assert(result.route[0] == 1);
    
    // 验证visited所有城市
    std::set<int> visited(result.route.begin(), result.route.end());
    assert(visited.count(1) > 0);
    assert(visited.count(2) > 0);
    assert(visited.count(3) > 0);
    
    std::cout << "[OK] test_greedy_tour_simple passed" << std::endl;
}

void test_greedy_tour_seed_stable() {
    Graph graph;
    for (int i = 1; i <= 4; i++) {
        graph.addCity(i, std::string(1, 'A' + i - 1), 
                     static_cast<double>(i-1), 0.0);
    }
    
    for (int i = 1; i < 4; i++) {
        graph.addEdge(i, i+1);
    }
    
    // 相同seed应产生相同结果
    auto result1 = graph.greedyTour(1, 42);
    auto result2 = graph.greedyTour(1, 42);
    
    assert(result1.route == result2.route);
    assert(result1.total_distance == result2.total_distance);
    
    std::cout << "[OK] test_greedy_tour_seed_stable passed" << std::endl;
}

void test_greedy_tour_cycle_returns_home() {
    Graph graph;
    // 创建环形图：1-2-3-1（允许重边）
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 1.0, 1.0);
    
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 1);
    
    auto result = graph.greedyTourCycle(1, 0);
    
    // 验证起点和终点相同
    assert(result.route[0] == result.route[result.route.size() - 1]);
    assert(result.is_cycle == true);
    
    std::cout << "[OK] test_greedy_tour_cycle_returns_home passed" << std::endl;
}

void test_greedy_tour_single_city() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    
    auto result = graph.greedyTour(1, 0);
    
    assert(result.start == 1);
    assert(result.route.size() == 1);
    assert(result.route[0] == 1);
    assert(result.total_distance == 0);
    
    std::cout << "[OK] test_greedy_tour_single_city passed" << std::endl;
}

void test_greedy_tour_disconnected() {
    Graph graph;
    // 分量1：1-2
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addEdge(1, 2);
    
    // 分量2：3（孤立）
    graph.addCity(3, "C", 10.0, 0.0);
    
    auto result = graph.greedyTour(1, 0);
    
    // 应该至少访问可达的城市
    assert(result.route[0] == 1);
    
    std::cout << "[OK] test_greedy_tour_disconnected passed" << std::endl;
}

void test_greedy_tour_visits_all() {
    Graph graph;
    // 完全连通的3个城市
    for (int i = 1; i <= 3; i++) {
        graph.addCity(i, std::string(1, 'A' + i - 1), 
                     static_cast<double>(i-1), 0.0);
    }
    
    // 添加足够的边使其连通
    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 3; j++) {
            if (i != j) {
                graph.addEdge(i, j);
            }
        }
    }
    
    auto result = graph.greedyTour(1, 0);
    
    // 验证访问了所有3个城市
    std::set<int> visited(result.route.begin(), result.route.end());
    assert(visited.size() == 3);
    
    std::cout << "[OK] test_greedy_tour_visits_all passed" << std::endl;
}

void test_greedy_tour_cycle_seed_stable() {
    Graph graph;
    for (int i = 1; i <= 3; i++) {
        graph.addCity(i, std::string(1, 'A' + i - 1), 
                     static_cast<double>(i-1), 0.0);
    }
    
    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 3; j++) {
            if (i != j) graph.addEdge(i, j);
        }
    }
    
    // 相同seed应产生相同结果
    auto result1 = graph.greedyTourCycle(1, 42);
    auto result2 = graph.greedyTourCycle(1, 42);
    
    assert(result1.route == result2.route);
    assert(result1.total_distance == result2.total_distance);
    
    std::cout << "[OK] test_greedy_tour_cycle_seed_stable passed" << std::endl;
}

int main() {
    std::cout << "Running Tour unit tests..." << std::endl;

    try {
        test_greedy_tour_simple();
        test_greedy_tour_seed_stable();
        test_greedy_tour_cycle_returns_home();
        test_greedy_tour_single_city();
        test_greedy_tour_disconnected();
        test_greedy_tour_visits_all();
        test_greedy_tour_cycle_seed_stable();

        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    }
}
