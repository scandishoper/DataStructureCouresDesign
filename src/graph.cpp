#include "graph.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <numeric>
#include <queue>
#include <set>
#include <functional>
#include <climits>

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

// ============ 最小补边算法 ============

ConnectResult Graph::addMinEdgesToConnect() {
    ConnectResult result;
    auto comps = connectedComponents();
    
    result.already_connected = (comps.size() <= 1);
    result.num_components = comps.size();
    result.added_edges.clear();
    result.added_total_weight = 0;

    // 如果已连通，无需补边
    if (result.already_connected) {
        return result;
    }

    // 构建分量之间的最短距离边
    struct CompEdge {
        int from_comp;
        int to_comp;
        int from_city;
        int to_city;
        long long weight;

        bool operator<(const CompEdge& other) const {
            return weight < other.weight;
        }
    };

    std::vector<CompEdge> comp_edges;

    // 计算每对分量之间的最短边
    for (int i = 0; i < static_cast<int>(comps.size()); i++) {
        for (int j = i + 1; j < static_cast<int>(comps.size()); j++) {
            long long min_weight = LLONG_MAX;
            int best_u = -1, best_v = -1;

            // 枚举分量i中的每个城市与分量j中的每个城市
            for (int u : comps[i]) {
                for (int v : comps[j]) {
                    long long w = getEdgeWeight(u, v);
                    if (w < min_weight) {
                        min_weight = w;
                        best_u = u;
                        best_v = v;
                    }
                }
            }

            if (best_u != -1) {
                comp_edges.push_back({i, j, best_u, best_v, min_weight});
            }
        }
    }

    // 在分量图上使用Kruskal算法求MST
    std::sort(comp_edges.begin(), comp_edges.end());

    // Union-Find用于检测环
    std::vector<int> parent(comps.size());
    for (int i = 0; i < static_cast<int>(comps.size()); i++) {
        parent[i] = i;
    }

    std::function<int(int)> find = [&](int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    };

    // Kruskal MST
    for (const auto& edge : comp_edges) {
        int root_i = find(edge.from_comp);
        int root_j = find(edge.to_comp);

        if (root_i != root_j) {
            // 添加边到图中
            addEdge(edge.from_city, edge.to_city);

            // 记录新增边
            result.added_edges.push_back({edge.from_city, edge.to_city, 
                                         static_cast<double>(edge.weight)});
            result.added_total_weight += edge.weight;

            // Union
            parent[root_i] = root_j;
        }
    }

    return result;
}

DijkstraResult Graph::dijkstra(int src) const {
    DijkstraResult result;
    result.src = src;

    // 检查源点是否存在
    if (findCityById(src) == nullptr) {
        return result;  // 空结果表示源点不存在
    }

    // 初始化：所有节点距离无穷大，除了源点距离为0
    std::map<int, long long> dist;
    std::map<int, bool> visited;
    
    for (const auto& city : cities_) {
        dist[city.id] = LLONG_MAX;
        visited[city.id] = false;
        result.parent[city.id] = -1;  // -1 表示无父节点
    }
    dist[src] = 0;
    result.parent[src] = -1;

    // 优先队列：(距离, 节点ID)
    // 自定义比较器使得最小距离优先
    auto cmp = [](const std::pair<long long, int>& a, const std::pair<long long, int>& b) {
        return a.first > b.first;
    };
    std::priority_queue<std::pair<long long, int>, 
                        std::vector<std::pair<long long, int>>,
                        decltype(cmp)> pq(cmp);
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        // 遍历 u 的所有出边
        for (const auto& edge : edges_) {
            if (edge.from != u) continue;
            
            int v = edge.to;
            long long weight = getEdgeWeight(edge.from, edge.to);

            // 松弛操作
            if (!visited[v] && dist[u] != LLONG_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                result.parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    result.dist = dist;
    return result;
}

TourResult Graph::greedyTour(int src, int seed) const {
    TourResult result;
    result.start = src;
    result.is_cycle = false;
    result.total_distance = 0;

    // 检查源点是否存在
    if (findCityById(src) == nullptr) {
        return result;  // 空结果
    }

    // 如果只有一个城市
    if (cities_.size() <= 1) {
        result.route.push_back(src);
        return result;
    }

    // 使用伪随机排列：根据seed排列城市ID以确保稳定输出
    std::vector<int> city_ids;
    for (const auto& city : cities_) {
        if (city.id != src) {
            city_ids.push_back(city.id);
        }
    }

    // 简单的可重复排列（使用seed）
    // seed为0时采用默认顺序（按ID）
    if (seed == 0) {
        std::sort(city_ids.begin(), city_ids.end());
    } else {
        // 使用seed做确定性排列
        std::srand(seed);
        for (int i = 0; i < static_cast<int>(city_ids.size()); i++) {
            int j = i + (std::rand() % (city_ids.size() - i));
            std::swap(city_ids[i], city_ids[j]);
        }
    }

    result.route.push_back(src);
    int current = src;

    // 贪心访问：按预定顺序依次选择目标，用Dijkstra求最短路
    for (int target : city_ids) {
        auto dijkResult = dijkstra(current);
        
        if (dijkResult.dist[target] == LLONG_MAX) {
            // 不可达，跳过
            continue;
        }

        // 追踪路径
        std::vector<int> path;
        int node = target;
        while (node != -1) {
            path.push_back(node);
            node = dijkResult.parent[node];
        }
        std::reverse(path.begin(), path.end());

        // 拼接到路由中（跳过第一个，它是current）
        for (int i = 1; i < static_cast<int>(path.size()); i++) {
            if (i > 1 || path[i] != current) {
                result.route.push_back(path[i]);
            }
        }

        result.total_distance += dijkResult.dist[target];
        current = target;
    }

    return result;
}

TourResult Graph::greedyTourCycle(int src, int seed) const {
    TourResult result = greedyTour(src, seed);
    result.is_cycle = true;

    // 从最后位置回到起点
    if (!result.route.empty()) {
        int last = result.route.back();
        auto dijkResult = dijkstra(last);
        
        if (dijkResult.dist[src] != LLONG_MAX) {
            // 追踪从last回到src的路径
            std::vector<int> path;
            int node = src;
            while (node != -1) {
                path.push_back(node);
                node = dijkResult.parent[node];
            }
            std::reverse(path.begin(), path.end());

            // 拼接路径（跳过起点）
            for (int i = 1; i < static_cast<int>(path.size()); i++) {
                result.route.push_back(path[i]);
            }

            result.total_distance += dijkResult.dist[src];
        }
    }

    return result;
}

MSTResult Graph::minimumSpanningTree() const {
    MSTResult result;
    result.edge_count = 0;
    result.total_weight = 0;

    if (cities_.empty()) {
        return result;
    }

    // 使用Prim算法求MST
    // 将有向边转换为无向边处理
    std::set<int> visited;
    std::priority_queue<std::pair<long long, std::pair<int, int>>,
                        std::vector<std::pair<long long, std::pair<int, int>>>,
                        std::greater<std::pair<long long, std::pair<int, int>>>> pq;

    // 从第一个城市开始
    int start = cities_[0].id;
    visited.insert(start);

    // 加入所有从start出发的边
    for (const auto& edge : edges_) {
        if (edge.from == start && visited.find(edge.to) == visited.end()) {
            long long weight = getEdgeWeight(edge.from, edge.to);
            pq.push({weight, {edge.from, edge.to}});
        }
        // 由于输入是有向图，也考虑反向边（无向处理）
        if (edge.to == start && visited.find(edge.from) == visited.end()) {
            long long weight = getEdgeWeight(edge.from, edge.to);
            pq.push({weight, {edge.to, edge.from}});
        }
    }

    while (!pq.empty() && visited.size() < cities_.size()) {
        auto [weight, uv] = pq.top();
        auto [u, v] = uv;
        pq.pop();

        if (visited.find(v) != visited.end()) {
            continue;  // v已访问，跳过
        }

        // 添加边到MST
        visited.insert(v);
        int u_min = std::min(u, v);
        int u_max = std::max(u, v);
        result.edges.push_back({u_min, u_max, static_cast<double>(weight)});
        result.total_weight += weight;
        result.edge_count++;

        // 加入所有从v出发的边
        for (const auto& edge : edges_) {
            if (edge.from == v && visited.find(edge.to) == visited.end()) {
                long long w = getEdgeWeight(edge.from, edge.to);
                pq.push({w, {edge.from, edge.to}});
            }
            // 反向边
            if (edge.to == v && visited.find(edge.from) == visited.end()) {
                long long w = getEdgeWeight(edge.from, edge.to);
                pq.push({w, {edge.to, edge.from}});
            }
        }
    }

    return result;
}
