#include <cassert>
#include <iostream>
#include <cmath>
#include <climits>
#include "graph.h"

void test_dijkstra_single_source() {
    Graph graph;
    // 创建简单线性图：1 -- 2 -- 3 -- 4
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 2.0, 0.0);
    graph.addCity(4, "D", 3.0, 0.0);
    
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    
    auto result = graph.dijkstra(1);
    
    // 验证源点
    assert(result.src == 1);
    
    // 验证距离（都是1，因为相邻点距离都是1）
    assert(result.dist[1] == 0);
    assert(result.dist[2] == 1);
    assert(result.dist[3] == 2);
    assert(result.dist[4] == 3);
    
    // 验证父节点
    assert(result.parent[1] == -1);  // 源点无父节点
    assert(result.parent[2] == 1);
    assert(result.parent[3] == 2);
    assert(result.parent[4] == 3);
    
    std::cout << "[OK] test_dijkstra_single_source passed" << std::endl;
}

void test_dijkstra_source_not_found() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addEdge(1, 2);
    
    auto result = graph.dijkstra(999);  // 不存在的源点
    
    // 距离映射应该为空（没有城市）
    assert(result.src == 999);
    assert(result.dist.empty());
    
    std::cout << "[OK] test_dijkstra_source_not_found passed" << std::endl;
}

void test_dijkstra_disconnected() {
    Graph graph;
    // 分量1：1-2
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addEdge(1, 2);
    
    // 分量2：3 (孤立)
    graph.addCity(3, "C", 10.0, 0.0);
    
    auto result = graph.dijkstra(1);
    
    // 1和2可达
    assert(result.dist[1] == 0);
    assert(result.dist[2] == 1);
    
    // 3不可达
    assert(result.dist[3] == LLONG_MAX);
    
    std::cout << "[OK] test_dijkstra_disconnected passed" << std::endl;
}

void test_dijkstra_triangle() {
    Graph graph;
    // 创建三角形，验证Dijkstra选择最短路
    // 1(0,0) -- 2(1,0) -- 3(1,1)
    //  \________________/
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 1.0, 1.0);
    
    graph.addEdge(1, 2);  // 距离 = 1
    graph.addEdge(2, 3);  // 距离 = 1
    graph.addEdge(1, 3);  // 距离 = sqrt(2) ≈ 1
    
    auto result = graph.dijkstra(1);
    
    assert(result.dist[1] == 0);
    assert(result.dist[2] == 1);
    
    // 1->3 的最短路应该是 1->3（距离1）而不是 1->2->3（距离2）
    long long dist_13 = std::llround(std::sqrt(1.0 + 1.0));  // sqrt(2) ≈ 1
    assert(result.dist[3] == dist_13);
    assert(result.parent[3] == 1);  // 直接从1到3
    
    std::cout << "[OK] test_dijkstra_triangle passed" << std::endl;
}

void test_dijkstra_path_recovery() {
    Graph graph;
    // 创建小图验证路径恢复
    // 1 -- 2 -- 3
    // |         |
    // +---- 4 --+
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 2.0, 0.0);
    graph.addCity(4, "D", 0.0, 1.0);
    
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(1, 4);
    graph.addEdge(4, 3);
    
    auto result = graph.dijkstra(1);
    
    // 从1到3的路径应该是 1->2->3 或 1->4->3
    // 两条路径长度都是2，具体取决于优先级
    assert(result.dist[3] == 2);
    
    // 验证路径可以恢复：从3往回走到1
    int current = 3;
    int path_length = 0;
    while (current != -1) {
        current = result.parent[current];
        path_length++;
    }
    // 从3回到源点1：3->parent->parent->1->(-1)，共3步（不含初始值）或4次循环
    assert(path_length >= 2);  // 至少经过一个中间节点
    
    std::cout << "[OK] test_dijkstra_path_recovery passed" << std::endl;
}

void test_dijkstra_all_reachable() {
    Graph graph;
    // 完全连通的小图
    for (int i = 1; i <= 3; i++) {
        graph.addCity(i, std::string(1, 'A' + i - 1), 
                     static_cast<double>(i-1), 0.0);
    }
    
    // 添加所有边（使其强连通）
    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 3; j++) {
            if (i != j) {
                graph.addEdge(i, j);
            }
        }
    }
    
    auto result = graph.dijkstra(1);
    
    // 所有节点都可达
    for (int i = 1; i <= 3; i++) {
        assert(result.dist[i] != LLONG_MAX);
    }
    
    // 距离正确
    assert(result.dist[1] == 0);
    assert(result.dist[2] == 1);  // 1->2
    assert(result.dist[3] == 2);  // 1->2->3 或 1->3
    
    std::cout << "[OK] test_dijkstra_all_reachable passed" << std::endl;
}

void test_dijkstra_complex_graph() {
    Graph graph;
    // 创建稍复杂的图，验证最短路算法的正确性
    // 5个城市排成一条线：1-2-3-4-5
    for (int i = 1; i <= 5; i++) {
        graph.addCity(i, std::string(1, 'A' + i - 1), 
                     static_cast<double>(i-1), 0.0);
    }
    
    // 添加路径：1->2->3->4->5，每条边距离为1
    for (int i = 1; i < 5; i++) {
        graph.addEdge(i, i+1);
    }
    
    auto result = graph.dijkstra(1);
    
    // 验证距离
    assert(result.dist[1] == 0);
    assert(result.dist[2] == 1);
    assert(result.dist[3] == 2);
    assert(result.dist[4] == 3);
    assert(result.dist[5] == 4);
    
    std::cout << "[OK] test_dijkstra_complex_graph passed" << std::endl;
}

int main() {
    std::cout << "Running Dijkstra unit tests..." << std::endl;

    try {
        test_dijkstra_single_source();
        test_dijkstra_source_not_found();
        test_dijkstra_disconnected();
        test_dijkstra_triangle();
        test_dijkstra_path_recovery();
        test_dijkstra_all_reachable();
        test_dijkstra_complex_graph();

        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    }
}
