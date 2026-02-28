#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <map>

// 错误状态枚举（接口冻结，来自 SPEC.md）
enum class Status {
    OK = 0,
    ERR_FILE_NOT_FOUND = 1,
    ERR_INVALID_CSV = 2,
    ERR_CITY_NOT_FOUND = 3,
    ERR_INVALID_PARAM = 4,
    ERR_GRAPH_EMPTY = 5,
    ERR_UNKNOWN = 99
};

// 城市结构（接口冻结，来自 SPEC.md）
struct City {
    int id;
    std::string name;
    double x;
    double y;
};

// 边结构（接口冻结，来自 SPEC.md）
struct Edge {
    int from;
    int to;
    double cost;
};

// 图管理类（接口冻结，来自 SPEC.md）
class Graph {
public:
    Graph();
    ~Graph();

    // 加载数据
    Status loadCities(const std::string& csvPath);
    Status loadEdges(const std::string& csvPath);

    // 保存数据
    Status saveCities(const std::string& csvPath) const;
    Status saveEdges(const std::string& csvPath) const;

    // 查询接口
    City* findCityById(int id);
    const City* findCityById(int id) const;
    std::vector<Edge*> getOutgoingEdges(int cityId);
    const std::vector<const Edge*> getOutgoingEdges(int cityId) const;

    // 获取统计信息
    int getCityCount() const;
    int getEdgeCount() const;

    // 清空数据
    void clear();

private:
    std::vector<City> cities_;
    std::vector<Edge> edges_;
    std::map<int, int> cityIdIndex_;  // cityId -> index in cities_ vector
};

#endif // GRAPH_H
