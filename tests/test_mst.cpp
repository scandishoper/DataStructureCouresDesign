#include <cassert>
#include <iostream>
#include <cmath>
#include "graph.h"

void test_mst_triangle() {
    Graph graph;
    // 创建三角形：1-2, 2-3, 1-3
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 0.5, std::sqrt(3.0) / 2.0);  // 等边三角形
    
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(1, 3);
    
    auto mstResult = graph.minimumSpanningTree();
    
    // MST应该有 n-1 = 2 条边
    assert(mstResult.edge_count == 2);
    assert(mstResult.edges.size() == 2);
    
    // 总权值应该是两条最短边的和（都是1）
    assert(mstResult.total_weight == 2);
    
    std::cout << "[OK] test_mst_triangle passed" << std::endl;
}

void test_mst_line() {
    Graph graph;
    // 创建线性图：1-2-3
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 2.0, 0.0);
    
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    
    auto mstResult = graph.minimumSpanningTree();
    
    // 应该有2条边
    assert(mstResult.edge_count == 2);
    
    // 总权值应该是 1 + 1 = 2
    assert(mstResult.total_weight == 2);
    
    std::cout << "[OK] test_mst_line passed" << std::endl;
}

void test_mst_square() {
    Graph graph;
    // 创建正方形：1(0,0), 2(1,0), 3(1,1), 4(0,1)
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 1.0, 1.0);
    graph.addCity(4, "D", 0.0, 1.0);
    
    // 添加所有边
    graph.addEdge(1, 2);  // 距离1
    graph.addEdge(2, 3);  // 距离1
    graph.addEdge(3, 4);  // 距离1
    graph.addEdge(4, 1);  // 距离1
    graph.addEdge(1, 3);  // 距离sqrt(2) ≈ 1
    graph.addEdge(2, 4);  // 距离sqrt(2) ≈ 1
    
    auto mstResult = graph.minimumSpanningTree();
    
    // MST应该有 n-1 = 3 条边
    assert(mstResult.edge_count == 3);
    
    // 总权值应该是三条权值为1的边
    assert(mstResult.total_weight == 3);
    
    std::cout << "[OK] test_mst_square passed" << std::endl;
}

void test_mst_single_city() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    
    auto mstResult = graph.minimumSpanningTree();
    
    // 单个城市的MST应该有0条边
    assert(mstResult.edge_count == 0);
    assert(mstResult.total_weight == 0);
    
    std::cout << "[OK] test_mst_single_city passed" << std::endl;
}

void test_mst_two_cities() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    
    graph.addEdge(1, 2);
    
    auto mstResult = graph.minimumSpanningTree();
    
    // 两个城市的MST应该有1条边
    assert(mstResult.edge_count == 1);
    assert(mstResult.total_weight == 1);
    
    std::cout << "[OK] test_mst_two_cities passed" << std::endl;
}

void test_mst_disconnected() {
    Graph graph;
    // 分量1：1-2
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addEdge(1, 2);
    
    // 分量2：3（孤立）
    graph.addCity(3, "C", 10.0, 0.0);
    
    auto mstResult = graph.minimumSpanningTree();
    
    // 不连通的图，MST只包含连通分量
    // 实际上从1开始可以到2，但无法到3
    assert(mstResult.edge_count == 1);  // 只有1-2这条边
    
    std::cout << "[OK] test_mst_disconnected passed" << std::endl;
}

void test_mst_edge_sorting() {
    Graph graph;
    // 创建小图验证边的排序
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 2.0, 0.0);
    
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(1, 3);
    
    auto mstResult = graph.minimumSpanningTree();
    
    // 验证边按(min, max)排序
    for (int i = 1; i < static_cast<int>(mstResult.edges.size()); i++) {
        int u1 = std::min(mstResult.edges[i-1].from, mstResult.edges[i-1].to);
        int v1 = std::max(mstResult.edges[i-1].from, mstResult.edges[i-1].to);
        int u2 = std::min(mstResult.edges[i].from, mstResult.edges[i].to);
        int v2 = std::max(mstResult.edges[i].from, mstResult.edges[i].to);
        
        assert(u1 < u2 || (u1 == u2 && v1 <= v2));
    }
    
    std::cout << "[OK] test_mst_edge_sorting passed" << std::endl;
}

void test_mst_complete_graph() {
    Graph graph;
    // 完全图：3个城市，所有边
    for (int i = 1; i <= 3; i++) {
        graph.addCity(i, std::string(1, 'A' + i - 1), 
                     static_cast<double>(i-1), 0.0);
    }
    
    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 3; j++) {
            if (i != j) {
                graph.addEdge(i, j);
            }
        }
    }
    
    auto mstResult = graph.minimumSpanningTree();
    
    // MST应该有 3-1 = 2 条边
    assert(mstResult.edge_count == 2);
    
    std::cout << "[OK] test_mst_complete_graph passed" << std::endl;
}

int main() {
    std::cout << "Running MST unit tests..." << std::endl;

    try {
        test_mst_triangle();
        test_mst_line();
        test_mst_square();
        test_mst_single_city();
        test_mst_two_cities();
        test_mst_disconnected();
        test_mst_edge_sorting();
        test_mst_complete_graph();

        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    }
}
