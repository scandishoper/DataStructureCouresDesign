# 代码片段：02_graph_interface

## Graph 类完整接口

**文件**: `include/graph.h` 第 68-130 行

```cpp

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

```

