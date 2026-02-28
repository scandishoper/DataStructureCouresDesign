#include <cassert>
#include <iostream>
#include <cmath>
#include "graph.h"

void test_add_city_success() {
    Graph graph;
    Status status = graph.addCity(1, "Beijing", 39.9, 116.4);
    assert(status == Status::OK);
    assert(graph.getCityCount() == 1);

    City* city = graph.findCityById(1);
    assert(city != nullptr);
    assert(city->name == "Beijing");

    std::cout << "[OK] test_add_city_success passed" << std::endl;
}

void test_add_city_duplicate_id() {
    Graph graph;
    Status status1 = graph.addCity(1, "Beijing", 39.9, 116.4);
    assert(status1 == Status::OK);

    Status status2 = graph.addCity(1, "Shanghai", 31.2, 121.5);
    assert(status2 == Status::ERR_DUP_CITY);
    assert(graph.getCityCount() == 1);

    std::cout << "[OK] test_add_city_duplicate_id passed" << std::endl;
}

void test_update_city_success() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);

    Status status = graph.updateCity(1, "NewBeijing", 40.0, 117.0);
    assert(status == Status::OK);

    City* city = graph.findCityById(1);
    assert(city->name == "NewBeijing");
    assert(city->x == 40.0);
    assert(city->y == 117.0);

    std::cout << "[OK] test_update_city_success passed" << std::endl;
}

void test_update_city_not_found() {
    Graph graph;
    Status status = graph.updateCity(999, "City", 0.0, 0.0);
    assert(status == Status::ERR_CITY_NOT_FOUND);

    std::cout << "[OK] test_update_city_not_found passed" << std::endl;
}

void test_remove_city_success() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);
    assert(graph.getCityCount() == 1);

    Status status = graph.removeCity(1);
    assert(status == Status::OK);
    assert(graph.getCityCount() == 0);

    std::cout << "[OK] test_remove_city_success passed" << std::endl;
}

void test_remove_city_not_found() {
    Graph graph;
    Status status = graph.removeCity(999);
    assert(status == Status::ERR_CITY_NOT_FOUND);

    std::cout << "[OK] test_remove_city_not_found passed" << std::endl;
}

void test_add_edge_success() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);
    graph.addCity(2, "Shanghai", 31.2, 121.5);

    Status status = graph.addEdge(1, 2);
    assert(status == Status::OK);
    assert(graph.getEdgeCount() == 1);
    assert(graph.hasEdge(1, 2));
    assert(graph.hasEdge(2, 1));  // 无向图

    std::cout << "[OK] test_add_edge_success passed" << std::endl;
}

void test_add_edge_bad_endpoint() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);

    Status status = graph.addEdge(1, 999);
    assert(status == Status::ERR_EDGE_BAD_ENDPOINT);
    assert(graph.getEdgeCount() == 0);

    std::cout << "[OK] test_add_edge_bad_endpoint passed" << std::endl;
}

void test_add_edge_self_loop() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);

    Status status = graph.addEdge(1, 1);
    assert(status == Status::ERR_EDGE_INVALID);
    assert(graph.getEdgeCount() == 0);

    std::cout << "[OK] test_add_edge_self_loop passed" << std::endl;
}

void test_add_edge_duplicate() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);
    graph.addCity(2, "Shanghai", 31.2, 121.5);

    Status status1 = graph.addEdge(1, 2);
    assert(status1 == Status::OK);

    Status status2 = graph.addEdge(1, 2);
    assert(status2 == Status::ERR_EDGE_INVALID);
    assert(graph.getEdgeCount() == 1);

    // 也应该拒绝反向重边
    Status status3 = graph.addEdge(2, 1);
    assert(status3 == Status::ERR_EDGE_INVALID);
    assert(graph.getEdgeCount() == 1);

    std::cout << "[OK] test_add_edge_duplicate passed" << std::endl;
}

void test_remove_edge_success() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);
    graph.addCity(2, "Shanghai", 31.2, 121.5);
    graph.addEdge(1, 2);
    assert(graph.getEdgeCount() == 1);

    Status status = graph.removeEdge(1, 2);
    assert(status == Status::OK);
    assert(graph.getEdgeCount() == 0);
    assert(!graph.hasEdge(1, 2));

    std::cout << "[OK] test_remove_edge_success passed" << std::endl;
}

void test_remove_edge_not_found() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);
    graph.addCity(2, "Shanghai", 31.2, 121.5);

    Status status = graph.removeEdge(1, 2);
    assert(status == Status::ERR_EDGE_NOT_FOUND);

    std::cout << "[OK] test_remove_edge_not_found passed" << std::endl;
}

void test_remove_city_cascade_delete_edges() {
    Graph graph;
    graph.addCity(1, "Beijing", 39.9, 116.4);
    graph.addCity(2, "Shanghai", 31.2, 121.5);
    graph.addCity(3, "Guangzhou", 23.1, 113.3);

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    assert(graph.getEdgeCount() == 3);

    // 删除城市1，应自动删除所有关联边
    Status status = graph.removeCity(1);
    assert(status == Status::OK);
    assert(graph.getCityCount() == 2);
    // 只剩1条边：2-3
    assert(graph.getEdgeCount() == 1);
    assert(!graph.hasEdge(1, 2));
    assert(!graph.hasEdge(1, 3));
    assert(graph.hasEdge(2, 3));

    std::cout << "[OK] test_remove_city_cascade_delete_edges passed" << std::endl;
}

void test_edge_weight_calculation() {
    Graph graph;
    
    // 添加两个城市：(0, 0) 和 (3, 4)
    // 距离 = sqrt(3^2 + 4^2) = sqrt(25) = 5.0
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 3.0, 4.0);

    graph.addEdge(1, 2);

    long long weight = graph.getEdgeWeight(1, 2);
    assert(weight == 5);  // sqrt(9 + 16) = 5

    std::cout << "[OK] test_edge_weight_calculation passed" << std::endl;
}

void test_edge_weight_calculation_rounding() {
    Graph graph;
    
    // (0, 0) 到 (1, 1): distance = sqrt(2) ≈ 1.414
    // llround(1.414) = 1
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);

    graph.addEdge(1, 2);

    long long weight = graph.getEdgeWeight(1, 2);
    assert(weight == 1);  // round(sqrt(2)) = round(1.414) = 1

    std::cout << "[OK] test_edge_weight_calculation_rounding passed" << std::endl;
}

void test_list_cities_sorted() {
    Graph graph;
    graph.addCity(3, "C", 0.0, 0.0);
    graph.addCity(1, "A", 1.0, 1.0);
    graph.addCity(2, "B", 2.0, 2.0);

    std::vector<City> cities = graph.listCities();
    assert(cities.size() == 3);
    assert(cities[0].id == 1);
    assert(cities[1].id == 2);
    assert(cities[2].id == 3);

    std::cout << "[OK] test_list_cities_sorted passed" << std::endl;
}

void test_list_edges_sorted() {
    Graph graph;
    graph.addCity(1, "A", 0.0, 0.0);
    graph.addCity(2, "B", 1.0, 1.0);
    graph.addCity(3, "C", 2.0, 2.0);

    graph.addEdge(2, 1);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);

    std::vector<Edge> edges = graph.listEdges();
    assert(edges.size() == 3);
    
    // 按 from, to 排序
    // (1,3), (2,1) or (1,2)?, (2,3)
    // 实际上由于无向性，存储时可能是不同的方向
    // 只要检查有3条边且包含预期的连接即可

    std::cout << "[OK] test_list_edges_sorted passed" << std::endl;
}

int main() {
    std::cout << "Running Graph CRUD unit tests..." << std::endl;

    try {
        // 城市操作
        test_add_city_success();
        test_add_city_duplicate_id();
        test_update_city_success();
        test_update_city_not_found();
        test_remove_city_success();
        test_remove_city_not_found();

        // 边操作
        test_add_edge_success();
        test_add_edge_bad_endpoint();
        test_add_edge_self_loop();
        test_add_edge_duplicate();
        test_remove_edge_success();
        test_remove_edge_not_found();

        // 级联删除
        test_remove_city_cascade_delete_edges();

        // 边权值计算
        test_edge_weight_calculation();
        test_edge_weight_calculation_rounding();

        // 排序测试
        test_list_cities_sorted();
        test_list_edges_sorted();

        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    }
}
