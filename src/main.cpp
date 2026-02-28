#include <iostream>
#include <string>
#include "storage.h"
#include "graph.h"

void printHelp() {
    std::cout << "Usage:\n"
              << "  netdesign --version\n"
              << "  netdesign --load <cities_file> <edges_file> --stats\n"
              << "  netdesign --save <cities_file> <edges_file>\n";
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        std::cout << "[OK] version=0.1" << std::endl;
        return 0;
    }

    std::string cmd = argv[1];

    if (cmd == "--version") {
        std::cout << "[OK] version=0.1" << std::endl;
        return 0;
    } else if (cmd == "--help" || cmd == "-h") {
        printHelp();
        return 0;
    } else if (cmd == "--load") {
        // netdesign --load <cities> <edges> [--stats|--connected|--components]
        if (argc < 4) {
            std::cerr << "[ERR:ERR_INVALID_PARAM] Usage: netdesign --load <cities> <edges> [--stats|--connected|--components]" << std::endl;
            return 1;
        }

        std::string citiesFile = argv[2];
        std::string edgesFile = argv[3];
        std::string subCmd = (argc > 4) ? argv[4] : "--stats";

        // 创建Storage并加载
        Storage storage;
        StorageErrorInfo cityErr = storage.loadCities(citiesFile);
        if (cityErr.error != StorageError::OK) {
            std::string errCode = "ERR_UNKNOWN";
            if (cityErr.error == StorageError::ERR_IO) errCode = "ERR_IO";
            else if (cityErr.error == StorageError::ERR_DUP_CITY) errCode = "ERR_DUP_CITY";
            else if (cityErr.error == StorageError::ERR_PARSE) errCode = "ERR_PARSE";

            if (cityErr.lineNumber > 0) {
                std::cerr << "[ERR:" << errCode << "] " << cityErr.message 
                          << " (line " << cityErr.lineNumber << ")" << std::endl;
            } else {
                std::cerr << "[ERR:" << errCode << "] " << cityErr.message << std::endl;
            }
            return 1;
        }

        StorageErrorInfo edgeErr = storage.loadEdges(edgesFile);
        if (edgeErr.error != StorageError::OK) {
            std::string errCode = "ERR_UNKNOWN";
            if (edgeErr.error == StorageError::ERR_IO) errCode = "ERR_IO";
            else if (edgeErr.error == StorageError::ERR_EDGE_BAD_ENDPOINT) errCode = "ERR_EDGE_BAD_ENDPOINT";
            else if (edgeErr.error == StorageError::ERR_EDGE_INVALID) errCode = "ERR_EDGE_INVALID";
            else if (edgeErr.error == StorageError::ERR_PARSE) errCode = "ERR_PARSE";

            if (edgeErr.lineNumber > 0) {
                std::cerr << "[ERR:" << errCode << "] " << edgeErr.message 
                          << " (line " << edgeErr.lineNumber << ")" << std::endl;
            } else {
                std::cerr << "[ERR:" << errCode << "] " << edgeErr.message << std::endl;
            }
            return 1;
        }

        // 构建Graph用于连通性分析
        Graph graph;
        for (const auto& city : storage.getCities()) {
            graph.addCity(city.id, city.name, city.x, city.y);
        }
        for (const auto& edge : storage.getEdges()) {
            graph.addEdge(edge.u_id, edge.v_id);
        }

        // 处理不同的子命令
        if (subCmd == "--stats") {
            std::cout << "[OK] cities=" << storage.getCityCount() 
                      << " edges=" << storage.getEdgeCount() << std::endl;
            return 0;
        } else if (subCmd == "--connected") {
            bool connected = graph.isConnected();
            auto comps = graph.connectedComponents();
            std::cout << "[OK] connected=" << (connected ? "true" : "false") 
                      << " comps=" << comps.size() << std::endl;
            return 0;
        } else if (subCmd == "--components") {
            auto comps = graph.connectedComponents();
            std::cout << "[OK] comps=" << comps.size() << std::endl;
            for (int i = 0; i < static_cast<int>(comps.size()); i++) {
                std::cout << "[OK] comp#" << (i+1) << " size=" << comps[i].size() << " ids=";
                for (int j = 0; j < static_cast<int>(comps[i].size()); j++) {
                    if (j > 0) std::cout << ",";
                    std::cout << comps[i][j];
                }
                std::cout << std::endl;
            }
            return 0;
        } else {
            std::cerr << "[ERR:ERR_INVALID_PARAM] Unknown subcommand: " << subCmd << std::endl;
            return 1;
        }

    } else if (cmd == "--save") {
        // netdesign --save <cities> <edges>
        if (argc < 4) {
            std::cerr << "[ERR:ERR_INVALID_PARAM] Usage: netdesign --save <cities> <edges>" << std::endl;
            return 1;
        }

        std::string citiesInFile = argv[2];
        std::string edgesInFile = argv[3];
        std::string citiesOutFile = (argc > 4) ? argv[4] : citiesInFile;
        std::string edgesOutFile = (argc > 5) ? argv[5] : edgesInFile;

        Storage storage;

        // 加载
        StorageErrorInfo cityErr = storage.loadCities(citiesInFile);
        if (cityErr.error != StorageError::OK) {
            std::string errCode = "ERR_IO";
            std::cerr << "[ERR:" << errCode << "] " << cityErr.message << std::endl;
            return 1;
        }

        StorageErrorInfo edgeErr = storage.loadEdges(edgesInFile);
        if (edgeErr.error != StorageError::OK) {
            std::string errCode = "ERR_IO";
            std::cerr << "[ERR:" << errCode << "] " << edgeErr.message << std::endl;
            return 1;
        }

        // 保存
        StorageErrorInfo saveCityErr = storage.saveCities(citiesOutFile);
        if (saveCityErr.error != StorageError::OK) {
            std::cerr << "[ERR:ERR_IO] " << saveCityErr.message << std::endl;
            return 1;
        }

        StorageErrorInfo saveEdgeErr = storage.saveEdges(edgesOutFile);
        if (saveEdgeErr.error != StorageError::OK) {
            std::cerr << "[ERR:ERR_IO] " << saveEdgeErr.message << std::endl;
            return 1;
        }

        std::cout << "[OK] saved " << citiesOutFile << " and " << edgesOutFile << std::endl;
        return 0;

    } else {
        std::cerr << "[ERR:ERR_INVALID_PARAM] Unknown command: " << cmd << std::endl;
        return 1;
    }
}
