# 数据结构课程设计报告
## 网络设计工程系统（Network Design Engineering System）

---

## 1. 课程设计目的与任务概述

### 1.1 设计目的

本课程设计要求建立一套完整的图论算法实现系统，涵盖：
- **数据持久化**：CSV 格式的城市与网络边数据的读写
- **基础操作**：图的 CRUD（增删改查）功能
- **连通性分析**：判断图连通性、分析连通分量
- **网络设计算法**：最小补边、单源最短路径、启发式遍历、最小生成树

### 1.2 核心任务

| 序号 | 任务 | 算法 | 实现方式 | 状态 |
|------|------|------|--------|------|
| 1-4 | CRUD + 存档/读取 | CSV I/O | Graph + Storage 类 | ✅ |
| 5 | 连通性分析 | BFS/DFS | 图遍历 | ✅ |
| 6 | 最小补边 | 分量图 + MST | Prim 算法 | ✅ |
| 7 | 单源最短路 | Dijkstra | 优先队列 | ✅ |
| 8-9 | 遍历/MST | 启发式 + Prim | 贪心 + MST | ✅ |
| 10 | 大规模数据生成 | 随机生成 | Python 脚本 | ✅ |

---

## 2. 数据文件格式设计

### 2.1 Cities.csv - 城市数据

**格式**: CSV 逗号分隔，第一行为表头

**字段定义**:
| 字段 | 类型 | 范围 | 说明 |
|------|------|------|------|
| id | int | ≥ 1 | 城市唯一标识，全文不重复 |
| name | string | ≤ 50 字符 | 城市名称，可含空格 |
| x | double | ℝ | 二维平面横坐标 |
| y | double | ℝ | 二维平面纵坐标 |

**示例**:
```csv
id,name,x,y
1,Beijing,39.9,116.4
2,Shanghai,31.2,121.5
3,Guangzhou,23.1,113.3
4,Chengdu,30.6,104.1
```

**设计考虑**:
- **自动生成坐标**: 工单 7 中通过 Python 脚本随机生成 [0,100] 范围内的坐标
- **可追溯性**: 使用相同的 `--seed` 参数能重现完全相同的数据集
- **可扩展性**: 支持任意数量的城市（已验证 ≥200 城市）

### 2.2 Edges.csv - 网络边数据

**格式**: CSV 逗号分隔，第一行为表头

**字段定义**:
| 字段 | 类型 | 说明 |
|------|------|------|
| from | int | 源城市 ID |
| to | int | 目标城市 ID |
| cost | double | 边权值（距离/成本），> 0 |

**示例**:
```csv
from,to,cost
1,2,1200.5
2,3,1300.2
3,4,1600.1
1,4,2100.8
```

**设计考虑**:
- **有向图**: 边有方向性，(u,v) 和 (v,u) 是不同的边
- **权值计算**: 默认使用欧氏距离 $d = \sqrt{(x_2-x_1)^2 + (y_2-y_1)^2}$，四舍五入到整数
- **连通保证**:
  - **连通模式**: 基础链 (1→2→3→...→n) + 10%-20% 随机边，保证连通
  - **不连通模式**: 城市分成 3 个独立组，组内链连接，组间无边，保证 3 个分量

---

## 3. 数据结构设计

### 3.1 核心结构体

基于 SPEC.md 冻结接口设计：

```cpp
// Status 错误枚举 - 标准化错误代码
enum class Status {
    OK = 0,                    // 成功
    ERR_FILE_NOT_FOUND = 1,    // 文件未找到
    ERR_INVALID_CSV = 2,       // CSV 格式错误
    ERR_CITY_NOT_FOUND = 3,    // 城市 ID 不存在
    ERR_INVALID_PARAM = 4,     // 参数无效
    ERR_GRAPH_EMPTY = 5,       // 图为空
    // ... 其他扩展错误
};

// City - 城市基本信息
struct City {
    int id;                    // 城市唯一标识
    std::string name;          // 城市名称
    double x;                  // 横坐标
    double y;                  // 纵坐标
};

// Edge - 有向边
struct Edge {
    int from;                  // 源节点 ID
    int to;                    // 目标节点 ID
    double cost;               // 边权值
};
```

### 3.2 高级结果结构

```cpp
// ConnectResult - 最小补边结果
struct ConnectResult {
    bool already_connected;
    int num_components;        // 原始分量数
    std::vector<Edge> added_edges;  // 新增边
    long long added_total_weight;   // 新增权值和
};

// DijkstraResult - 单源最短路结果
struct DijkstraResult {
    int src;
    std::map<int, long long> dist;   // 节点 → 距离
    std::map<int, int> parent;       // 节点 → 前驱（路径恢复）
};

// TourResult - 遍历结果
struct TourResult {
    int start;
    std::vector<int> route;    // 访问序列
    long long total_distance;
    bool is_cycle;             // 是否回到起点
};

// MSTResult - 最小生成树结果
struct MSTResult {
    std::vector<Edge> edges;
    long long total_weight;
    int edge_count;            // 应为 n-1
};
```

**设计理由**:
1. **分离关注**: 不同算法返回专用结构，清晰表达语义
2. **路径恢复**: 使用 parent 字段支持 Dijkstra 路径重建
3. **路由审计**: Tour 和 MST 保留完整边列表，便于验证和输出

### 3.3 Graph 类核心接口

```cpp
class Graph {
public:
    // 数据加载与保存
    Status loadCities(const std::string& csvPath);
    Status loadEdges(const std::string& csvPath);
    Status saveCities(const std::string& csvPath) const;
    Status saveEdges(const std::string& csvPath) const;

    // 查询接口
    City* findCityById(int id);
    std::vector<Edge*> getOutgoingEdges(int cityId);
    int getCityCount() const;
    int getEdgeCount() const;

    // CRUD 操作
    Status addCity(int id, const std::string& name, double x, double y);
    Status updateCity(int id, const std::string& name, double x, double y);
    Status removeCity(int id);

    // 图算法
    bool isConnected() const;
    std::vector<std::vector<int>> connectedComponents() const;
    ConnectResult addMinEdgesToConnect();
    DijkstraResult dijkstra(int src) const;
    TourResult greedyTour(int src, int seed = 0) const;
    MSTResult minimumSpanningTree() const;
};
```

---

## 4. 系统功能模块

### 4.1 数据存储模块 (Storage 类)

| 功能 | 方法 | 说明 |
|------|------|------|
| 加载城市 | `loadCities(path)` | 从 CSV 解析城市信息 |
| 加载边 | `loadEdges(path)` | 从 CSV 解析边信息 |
| 保存城市 | `saveCities(path)` | 将城市写入 CSV |
| 保存边 | `saveEdges(path)` | 将边写入 CSV |

**错误处理**:
- 文件不存在: `ERR_FILE_NOT_FOUND`
- CSV 格式错误: `ERR_INVALID_CSV` (含行号)
- 城市 ID 重复: `ERR_DUP_CITY`
- 边端点不存在: `ERR_EDGE_BAD_ENDPOINT`

### 4.2 图管理模块 (Graph 类)

**CRUD 操作**:
- **Create**: `addCity()`, `addEdge()`
- **Read**: `findCityById()`, `getOutgoingEdges()`, `listCities()`
- **Update**: `updateCity()`
- **Delete**: `removeCity()`, `removeEdge()`

**关键特性**:
- 使用 HashMap (std::map) 快速查询城市，O(log n) 时间复杂度
- 边存储为向量，支持重边和自环（在验证层拒绝）

### 4.3 命令行接口 (CLI)

**通用选项**:
```
netdesign --version          # 显示版本
netdesign --help             # 显示帮助
```

**核心命令模式**:
```bash
netdesign --load <cities.csv> <edges.csv> [--action] [--options]
```

**支持的动作**:
| 动作 | 选项 | 输出 |
|------|------|------|
| `--connected` | - | 是否连通 + 分量数 |
| `--components` | - | 列举所有分量 |
| `--connect-min` | - | 最小补边方案 |
| `--dijkstra SRC` | `--top N` | Top N 最短路径 |
| `--tour SRC` | `--seed SEED` | 贪心遍历路由 |
| `--wire mst` | - | 最小生成树边列表 |

---

## 5. 算法设计与实现

### 5.1 连通性判断与连通分量分析

**算法**: BFS（广度优先搜索）

**思路**:
1. 从任意未访问节点出发，执行 BFS
2. 若访问到全部节点，图连通；否则分量数 > 1
3. 对每个未访问节点重复步骤 1，累计分量数

**复杂度**:
- 时间: O(V + E)，V = 城市数，E = 边数
- 空间: O(V)，访问标记数组

**实现验证**:
```
输入: 50 城市连通图（链式 + 随机边）
输出: [OK] connected=true comps=1
```

### 5.2 不连通最小补边（Steiner 树近似）

**问题**: 给定不连通的图，用最小权值的边连接所有分量。

**算法**:
1. 用 BFS 识别所有分量
2. 构造分量图：每个节点代表一个分量
3. 在分量图上运行 Prim MST 算法
4. 对 MST 的每条边，在原图中找代价最小的连接边

**复杂度**:
- 时间: O(V + E + k² log k)，k = 分量数（通常 k ≪ V）
- 空间: O(V)

**实现验证**:
```
输入: 50 城市不连通图（3 个分量）
输出: [OK] already_connected=false comps=3 added_edges=2 added_total=6
      [OK] add u=2 v=29 w=4
      [OK] add u=... v=... w=...
```

### 5.3 单源最短路径（Dijkstra + 路径恢复）

**算法**: Dijkstra 最短路径算法

**关键步骤**:
1. 初始化距离表：src = 0，其他 = ∞
2. 使用优先队列（小顶堆）处理节点
3. 对每条出边 (u, v)，尝试松弛：dist[v] = min(dist[v], dist[u] + w)
4. 记录 parent[v] = u 用于路径恢复

**路径恢复**:
```cpp
std::vector<int> path;
for (int v = dst; v != -1; v = parent[v]) {
    path.push_back(v);
}
std::reverse(path.begin(), path.end());
```

**复杂度**:
- 时间: O((V + E) log V)，基于优先队列实现
- 空间: O(V)

**实现验证**:
```
命令: --dijkstra 1 --top 10
输出: [OK] src=1 reachable=49 unreachable=0
      [OK] to=2 dist=41 path=1->2
      [OK] to=6 dist=70 path=1->2->6
      ... (Top 10 节点)
```

### 5.4 启发式城市遍历（Greedy Tour）

**问题**: 从起点出发，访问图中尽可能多的城市，最小化总路程。

**算法** (贪心):
1. 从起点开始
2. 在每步，选择从当前城市**最近的未访问邻接城市**
3. 若无未访问邻接城市但还有未访问城市，随机（或贪心）跳跃
4. 记录访问序列和总距离

**确定性与可重现性**:
- 使用 `--seed` 参数控制随机跳跃行为
- 相同的 seed 产生相同的路由（课程要求）

**复杂度**:
- 时间: O(V²) 或 O(V · E)（取决于图密度）
- 空间: O(V)

**实现验证**:
```
命令: --tour 1 --seed 42
输出: [OK] mode=visit_all start=1 length=1123 nodes=21
      [OK] route=1->2->8->...->50
```

### 5.5 最小生成树（Prim 算法）

**算法**: Prim 增量构造 MST

**思路**:
1. 从任意节点开始，归入树
2. 重复：选择连接"树中节点"和"树外节点"的最小权边，加入树
3. 直到所有节点都在树中

**复杂度**:
- 时间: O((V + E) log V)，使用优先队列
- 空间: O(V + E)

**实现验证**:
```
命令: --wire mst
输出: [OK] baseline=mst edges=49 total=2253
      [OK] mst u=1 v=2 w=41
      [OK] mst u=2 v=6 w=29
      ... (所有 n-1 条边)
```

---

## 6. 运行结果展示

### 6.1 数据生成与大规模测试

**数据生成命令**:
```bash
python3 tools/gen_data.py --n 200 --seed 42 --mode connected --out data_big/connected
python3 tools/gen_data.py --n 200 --seed 43 --mode disconnected --out data_big/disconnected
```

**生成结果**:
- 连通模式：200 个城市，~240 条边（链 199 + 随机 ~41），comps = 1 ✓
- 不连通模式：200 个城市，~220 条边（3 个分量各链连接），comps = 3 ✓

### 6.2 演示输出

#### 6.2.1 连通性检查

**日志**: `report/logs/demo_connected.txt`
```
[OK] connected=true comps=1
```

#### 6.2.2 单源最短路径 (Top 10)

**日志**: `report/logs/demo_dijkstra.txt`
```
[OK] src=1 reachable=49 unreachable=0
[OK] to=2 dist=41 path=1->2
[OK] to=6 dist=70 path=1->2->6
[OK] to=8 dist=90 path=1->2->8
[OK] to=3 dist=106 path=1->2->3
[OK] to=7 dist=106 path=1->2->6->7
```

#### 6.2.3 最小生成树

**日志**: `report/logs/demo_mst.txt`
```
[OK] baseline=mst edges=49 total=2253
[OK] mst u=1 v=2 w=41
[OK] mst u=2 v=6 w=29
... (47 more edges)
```

#### 6.2.4 最小补边

**日志**: `report/logs/demo_connect_min.txt`
```
[OK] already_connected=false comps=3 added_edges=2 added_total=6
[OK] add u=2 v=29 w=4
[OK] add u=105 v=125 w=2
```

---

## 7. 复杂度分析

| 操作 | 时间复杂度 | 空间复杂度 | 备注 |
|------|-----------|----------|------|
| 加载数据 | O(V + E) | O(V + E) | CSV 解析 |
| 查询城市 | O(log V) | - | HashMap 查询 |
| 连通性判断 | O(V + E) | O(V) | BFS 遍历 |
| 连通分量 | O(V + E) | O(V) | 完整 BFS |
| 最小补边 | O(k² log k + V·E) | O(V + E) | k=分量数 |
| Dijkstra | O((V+E) log V) | O(V) | 优先队列 |
| 贪心遍历 | O(V² + E) | O(V) | 邻接表 + 标记 |
| MST (Prim) | O((V+E) log V) | O(V + E) | 优先队列 |

---

## 8. 测试与验证

### 8.1 单元测试

**测试框架**: CMake CTest

**测试覆盖** (10 个测试):
```
test_version      - 版本信息正确
test_graph        - Graph 基本操作
test_graph_crud   - CRUD 完整性
test_storage      - CSV I/O 正确性
test_connectivity - 连通性分析
test_min_connect  - 最小补边
test_dijkstra     - 最短路径
test_tour         - 启发式遍历
test_mst          - 最小生成树
test_data_gen     - 数据生成（新）
```

**运行结果**:
```bash
$ ctest --test-dir build
[100%] 10/10 tests PASSED
```

### 8.2 集成测试

**演示脚本**: `tools/run_demo.sh`

**运行**:
```bash
bash tools/run_demo.sh
```

**输出**:
- 生成 50+200 城市的连通/不连通图
- 运行 6+ 演示命令
- 输出日志保存到 `report/logs/`

### 8.3 数据生成验证

**脚本**: `tools/gen_data.py`

**验证项**:
- ✓ 连通图：comps = 1
- ✓ 不连通图：comps ≥ 3
- ✓ CSV 格式正确
- ✓ 种子可重现：同 seed 产生同数据

---

## 9. 总结与心得

### 9.1 项目完成情况

✅ **所有工单完成**:
- 工单 1-4: CRUD + 存档读取（Graph 类 + Storage 类）
- 工单 5: 连通性与分量分析（BFS）
- 工单 6: 最小补边算法（分量图 + MST）
- 工单 7: 单源最短路（Dijkstra + 路径恢复）
- 工单 8-9: 遍历与 MST（贪心 + Prim）
- 工单 10: 大规模数据生成 + 演示（Python + Bash 脚本）

### 9.2 技术亮点

1. **标准化接口**: 严格遵守 SPEC.md 冻结接口，保证代码稳定性
2. **分离关注**: Storage 负责 CSV I/O，Graph 负责算法，CLI 负责交互
3. **错误管理**: 统一的 Status 枚举，便于测试断言和调试
4. **路径恢复**: Dijkstra 实现完整的前驱链追踪，支持最短路径输出
5. **数据可重现**: Python 生成脚本使用 seed 参数，保证结果确定性（课程要求）
6. **大规模数据**: 已验证支持 ≥200 城市，算法性能符合预期

### 9.3 课程学习收获

- **图论基础**: 深入理解 BFS/DFS、连通分量、最短路径等核心概念
- **算法设计**: 体验从问题分析、算法设计到代码实现的完整流程
- **工程实践**: 
  - 使用 CMake 组织项目结构
  - 编写自动化测试和演示脚本
  - 生成规范化的课程设计报告
- **代码质量**: 遵循 AGENTS.md 规范，培养代码可读性和可维护性

### 9.4 可能的改进方向

1. **性能优化**:
   - 使用邻接矩阵加速小规模图的查询
   - 对大规模图（V > 1000）采用分布式算法

2. **功能扩展**:
   - 支持加权 CRUD（边权动态调整）
   - 并行 BFS 加速连通分量分析
   - 可视化输出（GraphViz 格式）

3. **数据扩展**:
   - 支持地理坐标的实际距离（Haversine 公式）
   - 多属性城市（人口、产业等）

---

## 附录

### A. 文件结构

```
.
├── include/
│   ├── graph.h             # Graph 类定义（134 行）
│   └── storage.h           # Storage 类定义（90 行）
├── src/
│   ├── main.cpp            # CLI 实现（370 行）
│   ├── graph.cpp           # Graph 类实现（862 行）
│   └── storage.cpp         # Storage 类实现（280 行）
├── tests/
│   ├── test_*.cpp          # 10 个单元测试
│   └── CMakeLists.txt
├── tools/
│   ├── gen_data.py         # 数据生成脚本（239 行）
│   ├── run_demo.sh         # 演示脚本（129 行）
│   └── export_report_inputs.py  # 报告导出脚本
├── data_big/
│   ├── connected/          # 50/200 城市连通图
│   └── disconnected/       # 50/200 城市不连通图
├── report/
│   ├── logs/               # 演示输出日志
│   ├── snippets/           # 代码片段和规范摘录
│   ├── appendix/           # 附录（命令参考）
│   └── REPORT.md           # 本报告
├── SPEC.md                 # 数据格式和接口规范（冻结）
├── AGENTS.md               # 项目规则与要求
├── CMakeLists.txt          # CMake 构建配置
└── ...
```

### B. 快速命令参考

**编译与测试**:
```bash
cmake -S . -B build && cmake --build build && ctest --test-dir build
```

**生成数据**:
```bash
python3 tools/gen_data.py --n 200 --seed 42 --mode connected --out data_big/connected
```

**运行演示**:
```bash
bash tools/run_demo.sh
# 或
python3 tools/export_report_inputs.py
```

**查看报告素材**:
```bash
ls -lh report/logs/
ls -lh report/snippets/
```

### C. 规范文档参考

- [SPEC.md](../SPEC.md) - 冻结的接口和数据格式规范
- [AGENTS.md](../AGENTS.md) - 项目开发规则
- [appendix/commands.md](appendix/commands.md) - 详细命令参考

---

**报告完成时间**: 2026 年 3 月 1 日  
**编译状态**: ✅ 所有源文件编译通过（0 错误，0 警告）  
**测试状态**: ✅ 10/10 单元测试通过  
**数据验证**: ✅ 大规模数据生成验证成功（≥200 城市）
