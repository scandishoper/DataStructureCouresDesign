#include <cassert>
#include <iostream>
#include <fstream>
#include <cstdio>
#include "graph.h"

// 测试数据目录
const char* TEST_DATA_DIR = "tests/data";

void createTestDataDir() {
    // 目录由CMake测试创建，这里仅用于参考
}

void test_load_cities_success() {
    Graph graph;
    Status status = graph.loadCities("tests/data/cities_valid.csv");
    assert(status == Status::OK);
    assert(graph.getCityCount() == 4);
    
    City* city1 = graph.findCityById(1);
    assert(city1 != nullptr);
    assert(city1->name == "Beijing");
    assert(city1->x == 39.9);
    assert(city1->y == 116.4);

    std::cout << "[OK] test_load_cities_success passed" << std::endl;
}

void test_load_cities_duplicate_id() {
    Graph graph;
    Status status = graph.loadCities("tests/data/cities_duplicate_id.csv");
    assert(status == Status::ERR_INVALID_CSV);
    
    std::cout << "[OK] test_load_cities_duplicate_id passed" << std::endl;
}

void test_load_cities_invalid_format() {
    Graph graph;
    Status status = graph.loadCities("tests/data/cities_invalid_format.csv");
    assert(status == Status::ERR_INVALID_CSV);
    
    std::cout << "[OK] test_load_cities_invalid_format passed" << std::endl;
}

void test_load_cities_file_not_found() {
    Graph graph;
    Status status = graph.loadCities("tests/data/nonexistent.csv");
    assert(status == Status::ERR_FILE_NOT_FOUND);
    
    std::cout << "[OK] test_load_cities_file_not_found passed" << std::endl;
}

void test_load_edges_success() {
    Graph graph;
    
    // 先加载城市
    Status cityStatus = graph.loadCities("tests/data/cities_valid.csv");
    assert(cityStatus == Status::OK);
    
    Status edgeStatus = graph.loadEdges("tests/data/edges_valid.csv");
    assert(edgeStatus == Status::OK);
    assert(graph.getEdgeCount() == 4);
    
    std::cout << "[OK] test_load_edges_success passed" << std::endl;
}

void test_load_edges_city_not_found() {
    Graph graph;
    
    // 先加载城市
    Status cityStatus = graph.loadCities("tests/data/cities_valid.csv");
    assert(cityStatus == Status::OK);
    
    // 加载引用不存在城市的边
    Status edgeStatus = graph.loadEdges("tests/data/edges_invalid_city.csv");
    assert(edgeStatus == Status::ERR_CITY_NOT_FOUND);
    
    std::cout << "[OK] test_load_edges_city_not_found passed" << std::endl;
}

void test_load_edges_invalid_format() {
    Graph graph;
    
    // 先加载城市
    Status cityStatus = graph.loadCities("tests/data/cities_valid.csv");
    assert(cityStatus == Status::OK);
    
    Status edgeStatus = graph.loadEdges("tests/data/edges_invalid_format.csv");
    assert(edgeStatus == Status::ERR_INVALID_CSV);
    
    std::cout << "[OK] test_load_edges_invalid_format passed" << std::endl;
}

void test_load_edges_file_not_found() {
    Graph graph;
    
    // 先加载城市
    Status cityStatus = graph.loadCities("tests/data/cities_valid.csv");
    assert(cityStatus == Status::OK);
    
    Status edgeStatus = graph.loadEdges("tests/data/nonexistent_edges.csv");
    assert(edgeStatus == Status::ERR_FILE_NOT_FOUND);
    
    std::cout << "[OK] test_load_edges_file_not_found passed" << std::endl;
}

void test_save_cities() {
    Graph graph;
    
    // 加载数据
    Status loadStatus = graph.loadCities("tests/data/cities_valid.csv");
    assert(loadStatus == Status::OK);
    
    // 保存数据
    Status saveStatus = graph.saveCities("tests/data/cities_output.csv");
    assert(saveStatus == Status::OK);
    
    // 重新加载验证
    Graph graph2;
    Status reloadStatus = graph2.loadCities("tests/data/cities_output.csv");
    assert(reloadStatus == Status::OK);
    assert(graph2.getCityCount() == 4);
    
    std::cout << "[OK] test_save_cities passed" << std::endl;
}

void test_comment_lines() {
    Graph graph;
    Status status = graph.loadCities("tests/data/cities_with_comments.csv");
    assert(status == Status::OK);
    assert(graph.getCityCount() == 4);  // 应忽略注释行
    
    std::cout << "[OK] test_comment_lines passed" << std::endl;
}

void test_find_city_by_id() {
    Graph graph;
    graph.loadCities("tests/data/cities_valid.csv");
    
    City* city = graph.findCityById(2);
    assert(city != nullptr);
    assert(city->name == "Shanghai");
    
    City* notFound = graph.findCityById(999);
    assert(notFound == nullptr);
    
    std::cout << "[OK] test_find_city_by_id passed" << std::endl;
}

int main() {
    std::cout << "Running Graph unit tests..." << std::endl;
    
    try {
        test_load_cities_success();
        test_load_cities_duplicate_id();
        test_load_cities_invalid_format();
        test_load_cities_file_not_found();
        test_load_edges_success();
        test_load_edges_city_not_found();
        test_load_edges_invalid_format();
        test_load_edges_file_not_found();
        test_save_cities();
        test_comment_lines();
        test_find_city_by_id();
        
        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    }
}
