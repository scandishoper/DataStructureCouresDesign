#include <cassert>
#include <iostream>
#include <fstream>
#include <cstdio>
#include "storage.h"

void test_load_cities_success() {
    Storage storage;
    StorageErrorInfo info = storage.loadCities("tests/data/cities_storage_valid.csv");
    
    assert(info.error == StorageError::OK);
    assert(storage.getCityCount() == 3);
    
    const auto& cities = storage.getCities();
    assert(cities[0].id == 1);
    assert(cities[0].name == "Beijing");
    assert(cities[0].desc == "Capital of China");

    std::cout << "[OK] test_load_cities_success passed" << std::endl;
}

void test_load_edges_success() {
    Storage storage;
    
    // 先加载城市
    StorageErrorInfo cityErr = storage.loadCities("tests/data/cities_storage_valid.csv");
    assert(cityErr.error == StorageError::OK);
    
    // 加载边
    StorageErrorInfo edgeErr = storage.loadEdges("tests/data/edges_storage_valid.csv");
    assert(edgeErr.error == StorageError::OK);
    assert(storage.getEdgeCount() == 2);

    const auto& edges = storage.getEdges();
    assert(edges[0].u_id == 1);
    assert(edges[0].v_id == 2);

    std::cout << "[OK] test_load_edges_success passed" << std::endl;
}

void test_duplicate_city_id() {
    Storage storage;
    StorageErrorInfo info = storage.loadCities("tests/data/cities_storage_duplicate.csv");
    
    assert(info.error == StorageError::ERR_DUP_CITY);
    assert(info.lineNumber == 4);  // 第4行是重复的

    std::cout << "[OK] test_duplicate_city_id passed" << std::endl;
}

void test_edge_bad_endpoint() {
    Storage storage;
    
    // 先加载城市
    StorageErrorInfo cityErr = storage.loadCities("tests/data/cities_storage_valid.csv");
    assert(cityErr.error == StorageError::OK);
    
    // 尝试加载引用不存在城市的边
    StorageErrorInfo edgeErr = storage.loadEdges("tests/data/edges_storage_bad_endpoint.csv");
    assert(edgeErr.error == StorageError::ERR_EDGE_BAD_ENDPOINT);
    assert(edgeErr.lineNumber == 3);  // 第3行有问题

    std::cout << "[OK] test_edge_bad_endpoint passed" << std::endl;
}

void test_self_loop() {
    Storage storage;
    
    // 先加载城市
    StorageErrorInfo cityErr = storage.loadCities("tests/data/cities_storage_valid.csv");
    assert(cityErr.error == StorageError::OK);
    
    // 尝试加载自环边
    StorageErrorInfo edgeErr = storage.loadEdges("tests/data/edges_storage_self_loop.csv");
    assert(edgeErr.error == StorageError::ERR_EDGE_INVALID);

    std::cout << "[OK] test_self_loop passed" << std::endl;
}

void test_duplicate_edge() {
    Storage storage;
    
    // 先加载城市
    StorageErrorInfo cityErr = storage.loadCities("tests/data/cities_storage_valid.csv");
    assert(cityErr.error == StorageError::OK);
    
    // 尝试加载重边
    StorageErrorInfo edgeErr = storage.loadEdges("tests/data/edges_storage_duplicate_edge.csv");
    assert(edgeErr.error == StorageError::ERR_EDGE_INVALID);

    std::cout << "[OK] test_duplicate_edge passed" << std::endl;
}

void test_file_not_found() {
    Storage storage;
    StorageErrorInfo info = storage.loadCities("tests/data/nonexistent.csv");
    
    assert(info.error == StorageError::ERR_IO);
    assert(info.lineNumber == 0);

    std::cout << "[OK] test_file_not_found passed" << std::endl;
}

void test_load_save_consistency() {
    // 第一次加载
    Storage storage1;
    StorageErrorInfo cityErr = storage1.loadCities("tests/data/cities_storage_valid.csv");
    assert(cityErr.error == StorageError::OK);
    
    StorageErrorInfo edgeErr = storage1.loadEdges("tests/data/edges_storage_valid.csv");
    assert(edgeErr.error == StorageError::OK);
    
    int originalCityCount = storage1.getCityCount();
    int originalEdgeCount = storage1.getEdgeCount();

    // 保存到临时文件
    std::string tmpCities = "tests/data/tmp_cities.csv";
    std::string tmpEdges = "tests/data/tmp_edges.csv";
    
    StorageErrorInfo saveCityErr = storage1.saveCities(tmpCities);
    assert(saveCityErr.error == StorageError::OK);
    
    StorageErrorInfo saveEdgeErr = storage1.saveEdges(tmpEdges);
    assert(saveEdgeErr.error == StorageError::OK);

    // 重新加载
    Storage storage2;
    cityErr = storage2.loadCities(tmpCities);
    assert(cityErr.error == StorageError::OK);
    
    edgeErr = storage2.loadEdges(tmpEdges);
    assert(edgeErr.error == StorageError::OK);

    // 验证一致性
    assert(storage2.getCityCount() == originalCityCount);
    assert(storage2.getEdgeCount() == originalEdgeCount);

    // 清理临时文件
    std::remove(tmpCities.c_str());
    std::remove(tmpEdges.c_str());

    std::cout << "[OK] test_load_save_consistency passed" << std::endl;
}

void test_comment_lines() {
    Storage storage;
    StorageErrorInfo info = storage.loadCities("tests/data/cities_storage_with_comments.csv");
    
    assert(info.error == StorageError::OK);
    assert(storage.getCityCount() == 3);  // 应该忽略注释行

    std::cout << "[OK] test_comment_lines passed" << std::endl;
}

int main() {
    std::cout << "Running Storage unit tests..." << std::endl;
    
    try {
        test_load_cities_success();
        test_load_edges_success();
        test_duplicate_city_id();
        test_edge_bad_endpoint();
        test_self_loop();
        test_duplicate_edge();
        test_file_not_found();
        test_load_save_consistency();
        test_comment_lines();
        
        std::cout << "\n[OK] all tests passed" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERR:ERR_UNKNOWN] " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "[ERR:ERR_UNKNOWN] Unknown error" << std::endl;
        return 1;
    }
}
