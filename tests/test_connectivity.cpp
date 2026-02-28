#include <cassert>
#include <iostream>
#include "graph.h"

void test_empty_graph() {
    Graph graph;
    assert(graph.isConnected() == true);
    auto comps = graph.connectedComponents();
    assert(comps.size() == 0);
    std::cout << "[OK] test_empty_graph passed" << std::endl;
}

void test_single_node() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    assert(graph.isConnected() == true);
    auto comps = graph.connectedComponents();
    assert(comps.size() == 1);
    assert(comps[0].size() == 1);
    assert(comps[0][0] == 1);
    std::cout << "[OK] test_single_node passed" << std::endl;
}

void test_two_nodes_no_edge() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);
    assert(graph.isConnected() == false);
    auto comps = graph.connectedComponents();
    assert(comps.size() == 2);
    assert(comps[0][0] == 1);
    assert(comps[1][0] == 2);
    std::cout << "[OK] test_two_nodes_no_edge passed" << std::endl;
}

void test_two_nodes_with_edge() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);
    graph.addEdge(1, 2);
    assert(graph.isConnected() == true);
    auto comps = graph.connectedComponents();
    assert(comps.size() == 1);
    assert(comps[0].size() == 2);
    assert(comps[0][0] == 1);
    assert(comps[0][1] == 2);
    std::cout << "[OK] test_two_nodes_with_edge passed" << std::endl;
}

void test_three_nodes_two_components() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);
    graph.addCity(3, "C", 2.0, 2.0);
    // 1-2 连接，3 单独
    graph.addEdge(1, 2);
    
    assert(graph.isConnected() == false);
    auto comps = graph.connectedComponents();
    assert(comps.size() == 2);
    
    // 第一个分量应该是 {1, 2}
    assert(comps[0][0] == 1);
    assert(comps[0][1] == 2);
    
    // 第二个分量应该是 {3}
    assert(comps[1][0] == 3);
    
    std::cout << "[OK] test_three_nodes_two_components passed" << std::endl;
}

void test_three_nodes_one_component() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);
    graph.addCity(3, "C", 2.0, 2.0);
    // 1-2-3 连接
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    
    assert(graph.isConnected() == true);
    auto comps = graph.connectedComponents();
    assert(comps.size() == 1);
    assert(comps[0].size() == 3);
    assert(comps[0][0] == 1);
    assert(comps[0][1] == 2);
    assert(comps[0][2] == 3);
    
    std::cout << "[OK] test_three_nodes_one_component passed" << std::endl;
}

void test_components_order() {
    Graph graph;
    // 创建多个分量，测试顺序
    graph.addCity(5, "E", 0.0, 0.0);
    graph.addCity(3, "C", 1.0, 1.0);
    graph.addCity(1, "A", 2.0, 2.0);
    graph.addCity(2, "B", 3.0, 3.0);
    graph.addCity(4, "D", 4.0, 4.0);
    
    // 分量：{1,2}, {3}, {4}, {5}
    graph.addEdge(1, 2);
    
    auto comps = graph.connectedComponents();
    assert(comps.size() == 4);
    
    // 检查分量顺序（按最小id）
    assert(comps[0][0] == 1);  // 第一个分量最小id是1
    assert(comps[1][0] == 3);  // 第二个分量最小id是3
    assert(comps[2][0] == 4);  // 第三个分量最小id是4
    assert(comps[3][0] == 5);  // 第四个分量最小id是5
    
    std::cout << "[OK] test_components_order passed" << std::endl;
}

void test_connected_component_ids_sorted() {
    Graph graph;
    // 添加城市时故意不按顺序
    graph.addCity(5, "E", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);
    graph.addCity(4, "D", 2.0, 2.0);
    graph.addCity(1, "A", 3.0, 3.0);
    graph.addCity(3, "C", 4.0, 4.0);
    
    // 创建一个分量：1-2-3-4-5
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    graph.addEdge(4, 5);
    
    auto comps = graph.connectedComponents();
    assert(comps.size() == 1);
    
    // 检查分量内的id是否升序
    for (int i = 0; i < static_cast<int>(comps[0].size()) - 1; i++) {
        assert(comps[0][i] < comps[0][i+1]);
    }
    
    std::cout << "[OK] test_connected_component_ids_sorted passed" << std::endl;
}

void test_isolated_nodes() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);
    graph.addCity(3, "C", 2.0, 2.0);
    // 无边，三个孤立点
    
    assert(graph.isConnected() == false);
    auto comps = graph.connectedComponents();
    assert(comps.size() == 3);
    for (const auto& comp : comps) {
        assert(comp.size() == 1);
    }
    
    std::cout << "[OK] test_isolated_nodes passed" << std::endl;
}

void test_complex_graph() {
    Graph graph;
    // 创建三个分量：
    // 分量1: 1-2-3-4
    // 分量2: 5-6
    // 分量3: 7
    
    for (int i = 1; i <= 7; i++) {
        graph.addCity(i, std::string(1, 'A' + i - 1), i * 1.0, i * 1.0);
    }
    
    // 分量1
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    
    // 分量2
    graph.addEdge(5, 6);
    
    // 分量3: 无边
    
    assert(graph.isConnected() == false);
    auto comps = graph.connectedComponents();
    assert(comps.size() == 3);
    
    // 检查分量大小
    assert(comps[0].size() == 4);  // {1,2,3,4}
    assert(comps[1].size() == 2);  // {5,6}
    assert(comps[2].size() == 1);  // {7}
    
    std::cout << "[OK] test_complex_graph passed" << std::endl;
}

int main() {
    std::cout << "Running Graph Connectivity unit tests..." << std::endl;

    try {
        test_empty_graph();
        test_single_node();
        test_two_nodes_no_edge();
        test_two_nodes_with_edge();
        test_three_nodes_two_components();
        test_three_nodes_one_component();
        test_components_order();
        test_connected_component_ids_sorted();
        test_isolated_nodes();
        test_complex_graph();

        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    }
}
