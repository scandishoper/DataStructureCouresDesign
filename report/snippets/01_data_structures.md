# 代码片段：01_data_structures

## 核心数据结构（Status、City、Edge）

**文件**: `include/graph.h` 第 8-42 行

```cpp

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

```


## 高级结果结构（ConnectResult、DijkstraResult、TourResult、MSTResult）

**文件**: `include/graph.h` 第 43-65 行

```cpp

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

```

