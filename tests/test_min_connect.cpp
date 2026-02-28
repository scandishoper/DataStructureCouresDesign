#include <cassert>
#include <iostream>
#include <cmath>
#include "graph.h"

void test_already_connected() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);
    graph.addEdge(1, 2);

    auto result = graph.addMinEdgesToConnect();
    assert(result.already_connected == true);
    assert(result.num_components == 1);
    assert(result.added_edges.size() == 0);
    assert(result.added_total_weight == 0);

    std::cout << "[OK] test_already_connected passed" << std::endl;
}

void test_two_components_connect() {
    Graph graph;
    // 分量1: 1-2
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 3.0, 4.0);
    graph.addEdge(1, 2);
    
    // 分量2: 3
    graph.addCity(3, "C", 10.0, 0.0);

    auto result = graph.addMinEdgesToConnect();
    assert(result.already_connected == false);
    assert(result.num_components == 2);
    assert(result.added_edges.size() == 1);
    
    // 新增边应该连接分量1和分量2
    // 最短应该是 1-3 或 2-3，距离分别为sqrt(100) = 10 和 sqrt(49+16) = ~√65 ≈ 8
    // 所以应该加 2-3，距离 = sqrt((10-3)^2 + (0-4)^2) = sqrt(49+16) = sqrt(65) ≈ 8
    assert(result.added_total_weight == std::llround(std::sqrt(49.0 + 16.0)));
    
    // 验证图现在连通
    assert(graph.isConnected() == true);

    std::cout << "[OK] test_two_components_connect passed" << std::endl;
}

void test_three_components() {
    Graph graph;
    // 分量1: 1
    graph.addCity(1, "A", 0.0, 0.0);
    
    // 分量2: 2
    graph.addCity(2, "B", 5.0, 0.0);
    
    // 分量3: 3
    graph.addCity(3, "C", 10.0, 0.0);

    auto result = graph.addMinEdgesToConnect();
    assert(result.already_connected == false);
    assert(result.num_components == 3);
    assert(result.added_edges.size() == 2);  // 需要2条边连接3个分量

    // 总权值：1-2距离=5, 2-3距离=5，总计10
    assert(result.added_total_weight == 10);

    // 验证图连通
    assert(graph.isConnected() == true);

    std::cout << "[OK] test_three_components passed" << std::endl;
}

void test_connect_already_connected() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addCity(3, "C", 2.0, 0.0);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);

    // 第一次补边（已连通，无操作）
    auto result1 = graph.addMinEdgesToConnect();
    assert(result1.already_connected == true);
    assert(result1.added_edges.size() == 0);

    // 第二次补边（应该仍然无操作）
    auto result2 = graph.addMinEdgesToConnect();
    assert(result2.already_connected == true);
    assert(result2.added_edges.size() == 0);

    std::cout << "[OK] test_connect_already_connected passed" << std::endl;
}

void test_two_components_simple() {
    Graph graph;
    // 分量1: 1, 2
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 3.0, 4.0);
    graph.addEdge(1, 2);
    
    // 分量2: 3, 4
    graph.addCity(3, "C", 100.0, 0.0);
    graph.addCity(4, "D", 100.0, 1.0);
    graph.addEdge(3, 4);

    auto result = graph.addMinEdgesToConnect();
    assert(result.already_connected == false);
    assert(result.num_components == 2);
    assert(result.added_edges.size() == 1);
    
    // 最短跨分量边应该是 2-3 或 2-4，距离分别为sqrt((100-3)^2+(0-4)^2) = sqrt(9409+16)
    // 和 sqrt((100-3)^2+(1-4)^2) = sqrt(9409+9)
    // 所以应该加 2-4
    long long expected = std::llround(std::sqrt(9409.0 + 9.0));
    assert(result.added_total_weight == expected);

    std::cout << "[OK] test_two_components_simple passed" << std::endl;
}

void test_four_components() {
    Graph graph;
    // 4个孤立点在一行
    for (int i = 1; i <= 4; i++) {
        graph.addCity(i, std::string(1, 'A' + i - 1), (i - 1) * 1.0, 0.0);
    }

    auto result = graph.addMinEdgesToConnect();
    assert(result.already_connected == false);
    assert(result.num_components == 4);
    assert(result.added_edges.size() == 3);  // 需要3条边连接4个分量

    // 最优应该是依次连接：1-2(1.0), 2-3(1.0), 3-4(1.0)，总计3.0
    assert(result.added_total_weight == 3);

    std::cout << "[OK] test_four_components passed" << std::endl;
}

void test_disconnect_then_reconnect() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 0.0);
    graph.addEdge(1, 2);
    
    graph.addCity(3, "C", 10.0, 0.0);

    // 第一次补边
    auto result1 = graph.addMinEdgesToConnect();
    assert(result1.added_edges.size() == 1);
    assert(graph.isConnected() == true);

    // 添加第四个孤立点
    graph.addCity(4, "D", 100.0, 0.0);

    // 现在应该有2个分量
    auto comps = graph.connectedComponents();
    assert(comps.size() == 2);

    // 再次补边
    auto result2 = graph.addMinEdgesToConnect();
    assert(result2.already_connected == false);
    assert(result2.num_components == 2);
    assert(result2.added_edges.size() == 1);
    assert(graph.isConnected() == true);

    std::cout << "[OK] test_disconnect_then_reconnect passed" << std::endl;
}

int main() {
    std::cout << "Running Min Connect unit tests..." << std::endl;

    try {
        test_already_connected();
        test_two_components_connect();
        test_three_components();
        test_connect_already_connected();
        test_two_components_simple();
        test_four_components();
        test_disconnect_then_reconnect();

        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    }
}
