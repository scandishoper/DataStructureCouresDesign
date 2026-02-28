#include "graph.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <numeric>
#include <queue>
#include <set>

Graph::Graph() = default;

Graph::~Graph() = default;

void Graph::clear() {
    cities_.clear();
    edges_.clear();
    cityIdIndex_.clear();
}

int Graph::getCityCount() const {
    return cities_.size();
}

int Graph::getEdgeCount() const {
    return edges_.size();
}

City* Graph::findCityById(int id) {
    auto it = cityIdIndex_.find(id);
    if (it == cityIdIndex_.end()) {
        return nullptr;
    }
    return &cities_[it->second];
}

const City* Graph::findCityById(int id) const {
    auto it = cityIdIndex_.find(id);
    if (it == cityIdIndex_.end()) {
        return nullptr;
    }
    return &cities_[it->second];
}

std::vector<Edge*> Graph::getOutgoingEdges(int cityId) {
    std::vector<Edge*> result;
    for (auto& edge : edges_) {
        if (edge.from == cityId) {
            result.push_back(&edge);
        }
    }
    return result;
}

const std::vector<const Edge*> Graph::getOutgoingEdges(int cityId) const {
    std::vector<const Edge*> result;
    for (const auto& edge : edges_) {
        if (edge.from == cityId) {
            result.push_back(&edge);
        }
    }
    return result;
}

// 辅助函数：去除字符串两端空格
static std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// 辅助函数：检查是否为注释行或空行
static bool isCommentOrEmpty(const std::string& line) {
    std::string trimmed = trim(line);
    return trimmed.empty() || trimmed[0] == '#';
}

Status Graph::loadCities(const std::string& csvPath) {
    std::ifstream file(csvPath);
    if (!file.is_open()) {
        return Status::ERR_FILE_NOT_FOUND;
    }

    cities_.clear();
    cityIdIndex_.clear();
    std::string line;
    int lineNum = 0;
    bool headerFound = false;

    // 找到头行（跳过注释和空行）
    while (std::getline(file, line)) {
        lineNum++;
        if (isCommentOrEmpty(line)) {
            continue;
        }
        
        // 检查头行格式
        std::string header = trim(line);
        if (header == "id,name,x,y") {
            headerFound = true;
            break;
        } else {
            return Status::ERR_INVALID_CSV;
        }
    }
    
    if (!headerFound) {
        return Status::ERR_INVALID_CSV;
    }

    // 读取数据行
    while (std::getline(file, line)) {
        lineNum++;
        
        // 跳过注释行和空行
        if (isCommentOrEmpty(line)) {
            continue;
        }

        std::string trimmedLine = trim(line);
        std::istringstream iss(trimmedLine);
        std::string token;
        std::vector<std::string> fields;

        // 按逗号分割
        while (std::getline(iss, token, ',')) {
            fields.push_back(trim(token));
        }

        // 检查字段数
        if (fields.size() != 4) {
            return Status::ERR_INVALID_CSV;
        }

        // 解析字段
        int id;
        std::string name;
        double x, y;

        try {
            id = std::stoi(fields[0]);
            name = fields[1];
            x = std::stod(fields[2]);
            y = std::stod(fields[3]);
        } catch (...) {
            return Status::ERR_INVALID_CSV;
        }

        // 检查id唯一性
        if (cityIdIndex_.find(id) != cityIdIndex_.end()) {
            return Status::ERR_INVALID_CSV;
        }

        // 添加城市
        cityIdIndex_[id] = cities_.size();
        cities_.push_back({id, name, x, y});
    }

    file.close();
    return Status::OK;
}

Status Graph::loadEdges(const std::string& csvPath) {
    std::ifstream file(csvPath);
    if (!file.is_open()) {
        return Status::ERR_FILE_NOT_FOUND;
    }

    edges_.clear();
    std::string line;
    int lineNum = 0;
    bool headerFound = false;

    // 找到头行（跳过注释和空行）
    while (std::getline(file, line)) {
        lineNum++;
        if (isCommentOrEmpty(line)) {
            continue;
        }
        
        // 检查头行格式
        std::string header = trim(line);
        if (header == "from,to,cost") {
            headerFound = true;
            break;
        } else {
            return Status::ERR_INVALID_CSV;
        }
    }
    
    if (!headerFound) {
        return Status::ERR_INVALID_CSV;
    }

    // 读取数据行
    while (std::getline(file, line)) {
        lineNum++;

        // 跳过注释行和空行
        if (isCommentOrEmpty(line)) {
            continue;
        }

        std::string trimmedLine = trim(line);
        std::istringstream iss(trimmedLine);
        std::string token;
        std::vector<std::string> fields;

        // 按逗号分割
        while (std::getline(iss, token, ',')) {
            fields.push_back(trim(token));
        }

        // 检查字段数
        if (fields.size() != 3) {
            return Status::ERR_INVALID_CSV;
        }

        // 解析字段
        int from, to;
        double cost;

        try {
            from = std::stoi(fields[0]);
            to = std::stoi(fields[1]);
            cost = std::stod(fields[2]);
        } catch (...) {
            return Status::ERR_INVALID_CSV;
        }

        // 检查from和to是否存在
        if (cityIdIndex_.find(from) == cityIdIndex_.end() ||
            cityIdIndex_.find(to) == cityIdIndex_.end()) {
            return Status::ERR_CITY_NOT_FOUND;
        }

        // 检查cost是否为正
        if (cost <= 0) {
            return Status::ERR_INVALID_CSV;
        }

        edges_.push_back({from, to, cost});
    }

    file.close();
    return Status::OK;
}

Status Graph::saveCities(const std::string& csvPath) const {
    std::ofstream file(csvPath);
    if (!file.is_open()) {
        return Status::ERR_FILE_NOT_FOUND;
    }

    // 写头行
    file << "id,name,x,y\n";

    // 写数据行
    for (const auto& city : cities_) {
        file << city.id << "," << city.name << "," << city.x << "," << city.y << "\n";
    }

    file.close();
    return Status::OK;
}

Status Graph::saveEdges(const std::string& csvPath) const {
    std::ofstream file(csvPath);
    if (!file.is_open()) {
        return Status::ERR_FILE_NOT_FOUND;
    }

    // 写头行
    file << "from,to,cost\n";

    // 写数据行
    for (const auto& edge : edges_) {
        file << edge.from << "," << edge.to << "," << edge.cost << "\n";
    }

    file.close();
    return Status::OK;
}

// ============ CRUD 操作实现 ============

Status Graph::addCity(int id, const std::string& name, double x, double y) {
    // 检查id是否已存在
    if (cityIdIndex_.find(id) != cityIdIndex_.end()) {
        return Status::ERR_DUP_CITY;
    }

    // 添加城市
    cityIdIndex_[id] = cities_.size();
    cities_.push_back({id, name, x, y});
    return Status::OK;
}

Status Graph::updateCity(int id, const std::string& name, double x, double y) {
    auto it = cityIdIndex_.find(id);
    if (it == cityIdIndex_.end()) {
        return Status::ERR_CITY_NOT_FOUND;
    }

    int idx = it->second;
    cities_[idx].name = name;
    cities_[idx].x = x;
    cities_[idx].y = y;
    return Status::OK;
}

Status Graph::removeCity(int id) {
    auto it = cityIdIndex_.find(id);
    if (it == cityIdIndex_.end()) {
        return Status::ERR_CITY_NOT_FOUND;
    }

    int idx = it->second;

    // 删除所有关联的边
    edges_.erase(
        std::remove_if(edges_.begin(), edges_.end(),
                       [id](const Edge& e) { return e.from == id || e.to == id; }),
        edges_.end()
    );

    // 删除城市
    cities_.erase(cities_.begin() + idx);

    // 重建索引映射
    cityIdIndex_.clear();
    for (int i = 0; i < static_cast<int>(cities_.size()); i++) {
        cityIdIndex_[cities_[i].id] = i;
    }

    return Status::OK;
}

std::vector<City> Graph::listCities() const {
    // 按 id 排序后返回
    std::vector<City> result = cities_;
    std::sort(result.begin(), result.end(),
              [](const City& a, const City& b) { return a.id < b.id; });
    return result;
}

Status Graph::addEdge(int from, int to) {
    // 检查端点是否存在
    if (cityIdIndex_.find(from) == cityIdIndex_.end() ||
        cityIdIndex_.find(to) == cityIdIndex_.end()) {
        return Status::ERR_EDGE_BAD_ENDPOINT;
    }

    // 检查自环
    if (from == to) {
        return Status::ERR_EDGE_INVALID;
    }

    // 检查重边（无向图：既不能有(from,to)也不能有(to,from)）
    for (const auto& edge : edges_) {
        if ((edge.from == from && edge.to == to) ||
            (edge.from == to && edge.to == from)) {
            return Status::ERR_EDGE_INVALID;
        }
    }

    // 计算边权值（欧氏距离）
    const City* cityFrom = findCityById(from);
    const City* cityTo = findCityById(to);
    double dx = cityFrom->x - cityTo->x;
    double dy = cityFrom->y - cityTo->y;
    double dist = std::sqrt(dx * dx + dy * dy);
    long long weight = std::llround(dist);

    // 添加边（保持有向性，从from到to）
    edges_.push_back({from, to, static_cast<double>(weight)});
    return Status::OK;
}

Status Graph::removeEdge(int from, int to) {
    auto it = std::find_if(
        edges_.begin(), edges_.end(),
        [from, to](const Edge& e) {
            return (e.from == from && e.to == to) || 
                   (e.from == to && e.to == from);
        }
    );

    if (it == edges_.end()) {
        return Status::ERR_EDGE_NOT_FOUND;
    }

    edges_.erase(it);
    return Status::OK;
}

std::vector<Edge> Graph::listEdges() const {
    // 按 from, to 排序后返回
    std::vector<Edge> result = edges_;
    std::sort(result.begin(), result.end(),
              [](const Edge& a, const Edge& b) {
                  if (a.from != b.from) return a.from < b.from;
                  return a.to < b.to;
              });
    return result;
}

bool Graph::hasEdge(int from, int to) const {
    return std::any_of(
        edges_.begin(), edges_.end(),
        [from, to](const Edge& e) {
            return (e.from == from && e.to == to) || 
                   (e.from == to && e.to == from);
        }
    );
}

long long Graph::getEdgeWeight(int from, int to) const {
    const City* cityFrom = findCityById(from);
    const City* cityTo = findCityById(to);
    
    if (cityFrom == nullptr || cityTo == nullptr) {
        return -1;
    }

    double dx = cityFrom->x - cityTo->x;
    double dy = cityFrom->y - cityTo->y;
    double dist = std::sqrt(dx * dx + dy * dy);
    return std::llround(dist);
}

// ============ 连通性分析 ============

bool Graph::isConnected() const {
    // 空图定义为连通
    if (cities_.empty()) {
        return true;
    }

    // 单点连通
    if (cities_.size() == 1) {
        return true;
    }

    // 使用 BFS 检查是否所有顶点都在一个连通分量中
    std::set<int> visited;
    std::queue<int> q;
    
    // 从第一个城市开始BFS
    q.push(cities_[0].id);
    visited.insert(cities_[0].id);

    while (!q.empty()) {
        int currentId = q.front();
        q.pop();

        // 找到所有与currentId相邻的城市
        for (const auto& edge : edges_) {
            int neighborId = -1;
            if (edge.from == currentId) {
                neighborId = edge.to;
            } else if (edge.to == currentId) {
                neighborId = edge.from;
            }

            if (neighborId != -1 && visited.find(neighborId) == visited.end()) {
                visited.insert(neighborId);
                q.push(neighborId);
            }
        }
    }

    // 如果访问的顶点数等于总城市数，则连通
    return visited.size() == cities_.size();
}

std::vector<std::vector<int>> Graph::connectedComponents() const {
    std::vector<std::vector<int>> result;

    // 空图返回空结果
    if (cities_.empty()) {
        return result;
    }

    std::set<int> visited;
    std::vector<int> cityIds;
    for (const auto& city : cities_) {
        cityIds.push_back(city.id);
    }
    std::sort(cityIds.begin(), cityIds.end());

    // 对每个未访问的城市进行BFS，找到其连通分量
    for (int cityId : cityIds) {
        if (visited.find(cityId) != visited.end()) {
            continue;
        }

        std::vector<int> component;
        std::queue<int> q;
        q.push(cityId);
        visited.insert(cityId);

        while (!q.empty()) {
            int currentId = q.front();
            q.pop();
            component.push_back(currentId);

            // 找到所有与currentId相邻的城市
            for (const auto& edge : edges_) {
                int neighborId = -1;
                if (edge.from == currentId) {
                    neighborId = edge.to;
                } else if (edge.to == currentId) {
                    neighborId = edge.from;
                }

                if (neighborId != -1 && visited.find(neighborId) == visited.end()) {
                    visited.insert(neighborId);
                    q.push(neighborId);
                }
            }
        }

        // 组件内排序
        std::sort(component.begin(), component.end());
        result.push_back(component);
    }

    // 按组件最小id排序
    std::sort(result.begin(), result.end(),
              [](const std::vector<int>& a, const std::vector<int>& b) {
                  return a[0] < b[0];
              });

    return result;
}
