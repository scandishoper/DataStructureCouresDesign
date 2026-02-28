#include "graph.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>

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
