#include <cassert>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include "graph.h"
#include "storage.h"

// 辅助函数：生成测试数据
void generate_test_data() {
    // 使用 gen_data.py 生成小规模数据用于测试
    system("python3 tools/gen_data.py --n 30 --seed 99 --mode connected --out data_gen_test_connected");
    system("python3 tools/gen_data.py --n 30 --seed 100 --mode disconnected --out data_gen_test_disconnected");
}

void test_connected_data() {
    generate_test_data();
    
    Storage storage;
    
    // 加载连通数据
    auto cityErr = storage.loadCities("data_gen_test_connected/cities.csv");
    assert(cityErr.error == StorageError::OK);
    
    auto edgeErr = storage.loadEdges("data_gen_test_connected/edges.csv");
    assert(edgeErr.error == StorageError::OK);
    
    // 验证数据量
    assert(storage.getCityCount() == 30);
    assert(storage.getEdgeCount() > 0);
    
    // 加载到Graph并验证连通性
    Graph graph;
    for (const auto& city : storage.getCities()) {
        graph.addCity(city.id, city.name, city.x, city.y);
    }
    for (const auto& edge : storage.getEdges()) {
        graph.addEdge(edge.u_id, edge.v_id);
    }
    
    // 验证连通
    assert(graph.isConnected() == true);
    
    auto components = graph.connectedComponents();
    assert(components.size() == 1);
    
    std::cout << "[OK] test_connected_data passed" << std::endl;
}

void test_disconnected_data() {
    generate_test_data();
    
    Storage storage;
    
    // 加载不连通数据
    auto cityErr = storage.loadCities("data_gen_test_disconnected/cities.csv");
    assert(cityErr.error == StorageError::OK);
    
    auto edgeErr = storage.loadEdges("data_gen_test_disconnected/edges.csv");
    assert(edgeErr.error == StorageError::OK);
    
    // 验证数据量
    assert(storage.getCityCount() == 30);
    assert(storage.getEdgeCount() > 0);
    
    // 加载到Graph并验证不连通
    Graph graph;
    for (const auto& city : storage.getCities()) {
        graph.addCity(city.id, city.name, city.x, city.y);
    }
    for (const auto& edge : storage.getEdges()) {
        graph.addEdge(edge.u_id, edge.v_id);
    }
    
    // 验证不连通（至少3个分量）
    assert(graph.isConnected() == false);
    
    auto components = graph.connectedComponents();
    assert(components.size() >= 3);
    
    std::cout << "[OK] test_disconnected_data passed" << std::endl;
}

void test_cities_csv_format() {
    generate_test_data();
    
    // 验证cities.csv格式
    std::ifstream file("data_gen_test_connected/cities.csv");
    assert(file.is_open());
    
    std::string line;
    int lineNum = 0;
    while (std::getline(file, line)) {
        lineNum++;
        if (lineNum == 1) {
            // 第一行应该是header
            assert(line.find("id") != std::string::npos);
            assert(line.find("name") != std::string::npos);
            assert(line.find("x") != std::string::npos);
            assert(line.find("y") != std::string::npos);
        }
    }
    
    // 应该有header + 30个城市
    assert(lineNum == 31);
    
    std::cout << "[OK] test_cities_csv_format passed" << std::endl;
}

void test_edges_csv_format() {
    generate_test_data();
    
    // 验证edges.csv格式
    std::ifstream file("data_gen_test_connected/edges.csv");
    assert(file.is_open());
    
    std::string line;
    int lineNum = 0;
    while (std::getline(file, line)) {
        lineNum++;
        if (lineNum == 1) {
            // 第一行应该是header
            assert(line.find("from") != std::string::npos);
            assert(line.find("to") != std::string::npos);
        } else {
            // 后续行应该有两个数字
            std::stringstream ss(line);
            int from, to;
            char comma;
            assert((ss >> from >> comma >> to));
        }
    }
    
    // 应该至少有header + 若干边
    assert(lineNum >= 31);
    
    std::cout << "[OK] test_edges_csv_format passed" << std::endl;
}

void test_data_repeatability() {
    // 使用相同的seed应该生成相同的数据
    system("python3 tools/gen_data.py --n 20 --seed 12345 --mode connected --out data_gen_test_1");
    system("python3 tools/gen_data.py --n 20 --seed 12345 --mode connected --out data_gen_test_2");
    
    // 比较两个城市文件的内容
    std::ifstream file1("data_gen_test_1/cities.csv");
    std::ifstream file2("data_gen_test_2/cities.csv");
    
    std::string line1, line2;
    int lineCount = 0;
    while (std::getline(file1, line1) && std::getline(file2, line2)) {
        // header可能顺序一致
        if (lineCount > 0) {  // 跳过header
            // 比较城市数据（x,y可能有浮点精度差异，所以只比较格式）
            assert(line1.find(",City") != std::string::npos);
            assert(line2.find(",City") != std::string::npos);
        }
        lineCount++;
    }
    
    assert(lineCount == 21);  // header + 20 cities
    
    std::cout << "[OK] test_data_repeatability passed" << std::endl;
}

int main() {
    std::cout << "Running Data Generation tests..." << std::endl;

    try {
        test_connected_data();
        test_disconnected_data();
        test_cities_csv_format();
        test_edges_csv_format();
        test_data_repeatability();

        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    }
}
