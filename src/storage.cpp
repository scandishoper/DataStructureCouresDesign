#include "storage.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <set>

Storage::Storage() = default;

Storage::~Storage() = default;

void Storage::clear() {
    cities_.clear();
    edges_.clear();
}

int Storage::getCityCount() const {
    return cities_.size();
}

int Storage::getEdgeCount() const {
    return edges_.size();
}

const std::vector<CityData>& Storage::getCities() const {
    return cities_;
}

const std::vector<EdgeData>& Storage::getEdges() const {
    return edges_;
}

// 辅助函数：去除字符串两端空格
static std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// 检查是否为注释行或空行
static bool isCommentOrEmpty(const std::string& line) {
    std::string trimmed = trim(line);
    return trimmed.empty() || trimmed[0] == '#';
}

// 判断一行是否为CSV表头（简单启发式：首个字段为 "id" 或 "u_id"）
static bool looksLikeHeader(const std::string& line) {
    std::istringstream iss(line);
    std::string firstField;
    std::getline(iss, firstField, ',');
    firstField = trim(firstField);
    return (firstField == "id" || firstField == "u_id" || 
            firstField == "name" || firstField == "from" || firstField == "to");
}

StorageErrorInfo Storage::loadCities(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return {StorageError::ERR_IO, "Cannot open file: " + path, 0};
    }

    cities_.clear();
    std::string line;
    int lineNumber = 0;
    std::set<int> seenIds;
    bool firstDataLine = true;

    while (std::getline(file, line)) {
        lineNumber++;

        // 跳过注释和空行
        if (isCommentOrEmpty(line)) {
            continue;
        }

        // 如果是第一条非注释/非空行，检查是否为表头，若是则跳过
        if (firstDataLine && looksLikeHeader(line)) {
            firstDataLine = false;
            continue;
        }
        
        firstDataLine = false;

        std::string trimmedLine = trim(line);
        std::istringstream iss(trimmedLine);
        std::string token;
        std::vector<std::string> fields;

        // 按逗号分割
        while (std::getline(iss, token, ',')) {
            fields.push_back(trim(token));
        }

        // 检查字段数（id,name,x,y[,desc]）
        if (fields.size() < 4 || fields.size() > 5) {
            return {StorageError::ERR_PARSE, 
                    "Invalid number of fields. Expected 4-5, got " + std::to_string(fields.size()), 
                    lineNumber};
        }

        // 解析字段
        int id;
        std::string name, desc;
        double x, y;

        try {
            id = std::stoi(fields[0]);
            name = fields[1];
            x = std::stod(fields[2]);
            y = std::stod(fields[3]);
            desc = (fields.size() == 5) ? fields[4] : "";
        } catch (...) {
            return {StorageError::ERR_PARSE, "Failed to parse numeric fields", lineNumber};
        }

        // 检查id唯一性
        if (seenIds.count(id) > 0) {
            return {StorageError::ERR_DUP_CITY, 
                    "Duplicate city id: " + std::to_string(id), 
                    lineNumber};
        }

        seenIds.insert(id);
        cities_.push_back({id, name, x, y, desc});
    }

    file.close();
    return {StorageError::OK, "Cities loaded successfully", 0};
}

StorageErrorInfo Storage::loadEdges(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return {StorageError::ERR_IO, "Cannot open file: " + path, 0};
    }

    edges_.clear();
    std::string line;
    int lineNumber = 0;
    std::set<std::pair<int, int>> seenEdges;
    bool firstDataLine = true;

    // 构建城市id集合用于快速查询
    std::set<int> cityIds;
    for (const auto& city : cities_) {
        cityIds.insert(city.id);
    }

    while (std::getline(file, line)) {
        lineNumber++;

        // 跳过注释和空行
        if (isCommentOrEmpty(line)) {
            continue;
        }

        // 如果是第一条非注释/非空行，检查是否为表头，若是则跳过
        if (firstDataLine && looksLikeHeader(line)) {
            firstDataLine = false;
            continue;
        }
        
        firstDataLine = false;

        std::string trimmedLine = trim(line);
        std::istringstream iss(trimmedLine);
        std::string token;
        std::vector<std::string> fields;

        // 按逗号分割
        while (std::getline(iss, token, ',')) {
            fields.push_back(trim(token));
        }

        // 检查字段数（u_id,v_id）
        if (fields.size() != 2) {
            return {StorageError::ERR_PARSE, 
                    "Invalid number of fields. Expected 2, got " + std::to_string(fields.size()), 
                    lineNumber};
        }

        // 解析字段
        int u_id, v_id;

        try {
            u_id = std::stoi(fields[0]);
            v_id = std::stoi(fields[1]);
        } catch (...) {
            return {StorageError::ERR_PARSE, "Failed to parse city ids", lineNumber};
        }

        // 检查端点是否存在
        if (cityIds.count(u_id) == 0 || cityIds.count(v_id) == 0) {
            return {StorageError::ERR_EDGE_BAD_ENDPOINT, 
                    "Edge references non-existent city: (" + std::to_string(u_id) + "," + std::to_string(v_id) + ")", 
                    lineNumber};
        }

        // 检查自环
        if (u_id == v_id) {
            return {StorageError::ERR_EDGE_INVALID, 
                    "Self-loop not allowed: (" + std::to_string(u_id) + "," + std::to_string(v_id) + ")", 
                    lineNumber};
        }

        // 检查重边
        if (seenEdges.count({u_id, v_id}) > 0) {
            return {StorageError::ERR_EDGE_INVALID, 
                    "Duplicate edge: (" + std::to_string(u_id) + "," + std::to_string(v_id) + ")", 
                    lineNumber};
        }

        seenEdges.insert({u_id, v_id});
        edges_.push_back({u_id, v_id});
    }

    file.close();
    return {StorageError::OK, "Edges loaded successfully", 0};
}

StorageErrorInfo Storage::saveCities(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        return {StorageError::ERR_IO, "Cannot open file for writing: " + path, 0};
    }

    // 写头行
    file << "id,name,x,y,desc\n";

    // 写数据行
    for (const auto& city : cities_) {
        file << city.id << "," << city.name << "," << city.x << "," << city.y << "," << city.desc << "\n";
    }

    file.close();
    return {StorageError::OK, "Cities saved successfully", 0};
}

StorageErrorInfo Storage::saveEdges(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        return {StorageError::ERR_IO, "Cannot open file for writing: " + path, 0};
    }

    // 写头行
    file << "u_id,v_id\n";

    // 写数据行
    for (const auto& edge : edges_) {
        file << edge.u_id << "," << edge.v_id << "\n";
    }

    file.close();
    return {StorageError::OK, "Edges saved successfully", 0};
}
