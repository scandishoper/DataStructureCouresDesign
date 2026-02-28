#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <map>

// 错误状态枚举（扩展以支持 CRUD 操作）
enum class Status {
    OK = 0,
    ERR_FILE_NOT_FOUND = 1,
    ERR_INVALID_CSV = 2,
    ERR_CITY_NOT_FOUND = 3,
    ERR_INVALID_PARAM = 4,
    ERR_GRAPH_EMPTY = 5,
    ERR_DUP_CITY = 6,           // 城市ID重复
    ERR_EDGE_BAD_ENDPOINT = 7,  // 边的端点不存在
    ERR_EDGE_INVALID = 8,       // 自环或重边
    ERR_EDGE_NOT_FOUND = 9,     // 边不存在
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

// 最小补边结构
struct ConnectResult {
    bool already_connected;       // 图已连通
    int num_components;           // 原始分量数（补边前）
    std::vector<Edge> added_edges; // 新增的边
    long long added_total_weight;  // 新增边总权值
};

// Dijkstra 最短路结构
struct DijkstraResult {
    int src;                              // 源节点ID
    std::map<int, long long> dist;        // 节点ID -> 距离
    std::map<int, int> parent;            // 节点ID -> 父节点（用于路径恢复）
};

// Tour 结果结构体
struct TourResult {
    int start;                    // 起始城市ID
    std::vector<int> route;       // 访问顺序的节点ID列表
    long long total_distance;     // 总路径长度
    bool is_cycle;               // 是否回到起点
};

// MST 结果结构体
struct MSTResult {
    std::vector<Edge> edges;      // MST 边列表（无向，存储时 from <= to）
    long long total_weight;       // 总权值
    int edge_count;              // 边数（应为 n-1）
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

    // CRUD 操作：城市
    Status addCity(int id, const std::string& name, double x, double y);
    Status updateCity(int id, const std::string& name, double x, double y);
    Status removeCity(int id);
    std::vector<City> listCities() const;  // 按id排序

    // CRUD 操作：边
    Status addEdge(int from, int to);
    Status removeEdge(int from, int to);
    std::vector<Edge> listEdges() const;  // 按from,to排序
    bool hasEdge(int from, int to) const;

    // 工具函数：计算边权值（欧氏距离，四舍五入）
    long long getEdgeWeight(int from, int to) const;

    // 连通性分析
    bool isConnected() const;
    std::vector<std::vector<int>> connectedComponents() const;

    // 最小补边：保留现有边，最小化新增边的总权值以连接所有分量
    ConnectResult addMinEdgesToConnect();

    // Dijkstra 单源最短路径
    DijkstraResult dijkstra(int src) const;

    // 启发式遍历所有城市（允许重复路径）
    TourResult greedyTour(int src, int seed = 0) const;      // 访问所有，不必回到起点
    TourResult greedyTourCycle(int src, int seed = 0) const; // 访问所有，回到起点

    // 最小生成树
    MSTResult minimumSpanningTree() const;

    // 清空数据
    void clear();

private:
    std::vector<City> cities_;
    std::vector<Edge> edges_;
    std::map<int, int> cityIdIndex_;  // cityId -> index in cities_ vector
};

#endif // GRAPH_H
