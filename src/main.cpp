#include <iostream>
#include <string>
#include <algorithm>
#include <climits>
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
        } else if (subCmd == "--connect-min") {
            auto result = graph.addMinEdgesToConnect();
            std::cout << "[OK] already_connected=" << (result.already_connected ? "true" : "false")
                      << " comps=" << result.num_components 
                      << " added_edges=" << result.added_edges.size()
                      << " added_total=" << result.added_total_weight << std::endl;
            
            // 输出新增边（按(min(u,v), max(u,v))排序）
            auto edges_sorted = result.added_edges;
            std::sort(edges_sorted.begin(), edges_sorted.end(),
                      [](const Edge& a, const Edge& b) {
                          int au = std::min(a.from, a.to);
                          int av = std::max(a.from, a.to);
                          int bu = std::min(b.from, b.to);
                          int bv = std::max(b.from, b.to);
                          if (au != bu) return au < bu;
                          return av < bv;
                      });
            
            for (const auto& edge : edges_sorted) {
                std::cout << "[OK] add u=" << edge.from << " v=" << edge.to 
                          << " w=" << static_cast<long long>(edge.cost) << std::endl;
            }
            
            std::cout << "[OK] connected_after=" << (graph.isConnected() ? "true" : "false") << std::endl;
            return 0;
        } else if (subCmd == "--dijkstra") {
            // netdesign --load <cities> <edges> --dijkstra <src_id> [--top <k>]
            if (argc < 6) {
                std::cerr << "[ERR:ERR_INVALID_PARAM] Usage: netdesign --load <cities> <edges> --dijkstra <src_id> [--top <k>]" << std::endl;
                return 1;
            }
            
            int src_id = std::stoi(argv[5]);
            int k = -1;  // -1 means show all
            
            // 检查是否有 --top <k>
            if (argc >= 8 && std::string(argv[6]) == "--top") {
                k = std::stoi(argv[7]);
            }
            
            // 检查源点是否存在
            if (graph.findCityById(src_id) == nullptr) {
                std::cout << "[ERR:CITY_NOT_FOUND]" << std::endl;
                return 1;
            }
            
            // 运行Dijkstra
            auto dijkResult = graph.dijkstra(src_id);
            
            // 统计可达和不可达节点
            int reachable = 0;
            int unreachable = 0;
            std::vector<std::pair<long long, int>> reachable_nodes;  // (dist, node_id)
            
            for (const auto& city : graph.listCities()) {
                if (city.id == src_id) continue;  // 不统计源点
                
                if (dijkResult.dist[city.id] == LLONG_MAX) {
                    unreachable++;
                } else {
                    reachable++;
                    reachable_nodes.push_back({dijkResult.dist[city.id], city.id});
                }
            }
            
            // 按距离排序，距离相同按node_id排序
            std::sort(reachable_nodes.begin(), reachable_nodes.end(),
                      [](const auto& a, const auto& b) {
                          if (a.first != b.first) return a.first < b.first;
                          return a.second < b.second;
                      });
            
            // 输出统计信息
            std::cout << "[OK] src=" << src_id << " reachable=" << reachable 
                      << " unreachable=" << unreachable << std::endl;
            
            // 输出路径信息
            int count = 0;
            for (const auto& [dist, to_id] : reachable_nodes) {
                if (k > 0 && count >= k) break;
                
                // 恢复路径
                std::string path;
                int current = to_id;
                std::vector<int> path_nodes;
                
                while (current != -1) {
                    path_nodes.push_back(current);
                    current = dijkResult.parent[current];
                }
                
                // 反向输出路径
                std::reverse(path_nodes.begin(), path_nodes.end());
                for (int i = 0; i < static_cast<int>(path_nodes.size()); i++) {
                    if (i > 0) path += "->";
                    path += std::to_string(path_nodes[i]);
                }
                
                std::cout << "[OK] to=" << to_id << " dist=" << dist << " path=" << path << std::endl;
                count++;
            }
            
            return 0;
        } else if (subCmd == "--tour") {
            // netdesign --load <cities> <edges> --tour <src_id> [--seed <seed>]
            if (argc < 6) {
                std::cerr << "[ERR:ERR_INVALID_PARAM] Usage: netdesign --load <cities> <edges> --tour <src_id> [--seed <seed>]" << std::endl;
                return 1;
            }
            
            int src_id = std::stoi(argv[5]);
            int seed = 0;
            
            // 检查是否有 --seed
            if (argc >= 8 && std::string(argv[6]) == "--seed") {
                seed = std::stoi(argv[7]);
            }
            
            // 检查源点是否存在
            if (graph.findCityById(src_id) == nullptr) {
                std::cout << "[ERR:CITY_NOT_FOUND]" << std::endl;
                return 1;
            }
            
            auto tourResult = graph.greedyTour(src_id, seed);
            
            std::cout << "[OK] mode=visit_all start=" << tourResult.start 
                      << " length=" << tourResult.total_distance 
                      << " nodes=" << tourResult.route.size() << std::endl;
            
            // 输出路由
            std::cout << "[OK] route=";
            for (int i = 0; i < static_cast<int>(tourResult.route.size()); i++) {
                if (i > 0) std::cout << "->";
                std::cout << tourResult.route[i];
            }
            std::cout << std::endl;
            
            return 0;
        } else if (subCmd == "--tour-cycle") {
            // netdesign --load <cities> <edges> --tour-cycle <src_id> [--seed <seed>]
            if (argc < 6) {
                std::cerr << "[ERR:ERR_INVALID_PARAM] Usage: netdesign --load <cities> <edges> --tour-cycle <src_id> [--seed <seed>]" << std::endl;
                return 1;
            }
            
            int src_id = std::stoi(argv[5]);
            int seed = 0;
            
            // 检查是否有 --seed
            if (argc >= 8 && std::string(argv[6]) == "--seed") {
                seed = std::stoi(argv[7]);
            }
            
            // 检查源点是否存在
            if (graph.findCityById(src_id) == nullptr) {
                std::cout << "[ERR:CITY_NOT_FOUND]" << std::endl;
                return 1;
            }
            
            auto tourResult = graph.greedyTourCycle(src_id, seed);
            
            std::cout << "[OK] mode=tour_cycle start=" << tourResult.start 
                      << " length=" << tourResult.total_distance 
                      << " nodes=" << tourResult.route.size() << std::endl;
            
            // 输出路由
            std::cout << "[OK] route=";
            for (int i = 0; i < static_cast<int>(tourResult.route.size()); i++) {
                if (i > 0) std::cout << "->";
                std::cout << tourResult.route[i];
            }
            std::cout << std::endl;
            
            return 0;
        } else if (subCmd == "--wire") {
            // netdesign --load <cities> <edges> --wire mst
            if (argc < 6) {
                std::cerr << "[ERR:ERR_INVALID_PARAM] Usage: netdesign --load <cities> <edges> --wire mst" << std::endl;
                return 1;
            }
            
            std::string wireType = argv[5];
            
            if (wireType == "mst") {
                auto mstResult = graph.minimumSpanningTree();
                
                std::cout << "[OK] baseline=mst edges=" << mstResult.edge_count 
                          << " total=" << mstResult.total_weight << std::endl;
                
                // 输出边（按(min(u,v), max(u,v))排序）
                auto edges_sorted = mstResult.edges;
                std::sort(edges_sorted.begin(), edges_sorted.end(),
                          [](const Edge& a, const Edge& b) {
                              int au = std::min(a.from, a.to);
                              int av = std::max(a.from, a.to);
                              int bu = std::min(b.from, b.to);
                              int bv = std::max(b.from, b.to);
                              if (au != bu) return au < bu;
                              return av < bv;
                          });
                
                for (const auto& edge : edges_sorted) {
                    std::cout << "[OK] mst u=" << std::min(edge.from, edge.to) 
                              << " v=" << std::max(edge.from, edge.to) 
                              << " w=" << static_cast<long long>(edge.cost) << std::endl;
                }
                
                return 0;
            } else {
                std::cerr << "[ERR:ERR_INVALID_PARAM] Unknown wire type: " << wireType << std::endl;
                return 1;
            }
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
