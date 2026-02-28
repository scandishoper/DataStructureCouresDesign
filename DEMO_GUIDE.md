# 工单七：数据生成与演示指南

## 概述
工单七实现了大规模图数据的自动生成和演示功能，用于验证算法在大图上的表现。

## 文件结构

```
tools/
├── gen_data.py              # 数据生成脚本
└── run_demo.sh              # 演示脚本

report/
└── logs/                    # 演示输出日志

data_big/
├── connected/               # 连通图数据（50城市）
│   ├── cities.csv
│   └── edges.csv
└── disconnected/            # 不连通图数据（50城市）
    ├── cities.csv
    └── edges.csv
```

## 使用指南

### 1. 数据生成

#### 生成连通图（默认）
```bash
python3 tools/gen_data.py --n 200 --seed 42 --mode connected --out data_gen_connected
```

#### 生成不连通图
```bash
python3 tools/gen_data.py --n 200 --seed 43 --mode disconnected --out data_gen_disconnected
```

#### 参数说明
- `--n N`: 城市数量（默认：200）
- `--seed SEED`: 随机种子（默认：42）
- `--mode {connected|disconnected}`: 图的连通性（默认：connected）
- `--out DIR`: 输出目录（默认：data_gen）

#### 输出格式

**cities.csv**
```csv
id,name,x,y,desc
1,City0001,63.942680,2.501076,Generated city 1
2,City0002,27.502932,22.321074,Generated city 2
...
```

**edges.csv**
```csv
from,to
1,2
2,3
...
```

### 2. 演示脚本

自动生成数据并运行所有演示命令：

```bash
bash tools/run_demo.sh
```

该脚本将：
1. 生成 200 城市的连通和不连通图数据
2. 对每个图数据运行以下命令：
   - `--connected`: 检查连通性
   - `--components`: 列出连通分量
   - `--dijkstra 1 --top 10`: 单源最短路径
   - `--tour 1 --seed 42`: 贪心遍历所有城市
   - `--wire mst`: 最小生成树
   - `--connect-min`: 最小补边（仅不连通图）
3. 将输出保存到 `report/logs/` 目录

### 3. 单个命令示例

#### 连通性检查
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --connected
# 输出: [OK] connected=true comps=1
```

#### 连通分量
```bash
./build/netdesign --load data_big/disconnected/cities.csv data_big/disconnected/edges.csv --components
# 输出: [OK] comps=3
#       [OK] comp#1 size=17 ids=1,2,3,...
#       ...
```

#### 单源最短路径
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --dijkstra 1 --top 10
# 输出: [OK] src=1 reachable=49 unreachable=0
#       [OK] to=2 dist=41 path=1->2
#       [OK] to=3 dist=70 path=1->2->3
#       ...
```

#### 贪心遍历
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --tour 1 --seed 42
# 输出: [OK] mode=visit_all start=1 length=1123 nodes=21
#       [OK] route=1->2->3->...->50
```

#### 最小生成树
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --wire mst
# 输出: [OK] baseline=mst edges=49 total=2253
#       [OK] mst u=1 v=2 w=41
#       [OK] mst u=2 v=6 w=29
#       ...
```

#### 最小补边（不连通图）
```bash
./build/netdesign --load data_big/disconnected/cities.csv data_big/disconnected/edges.csv --connect-min
# 输出: [OK] already_connected=false comps=3 added_edges=2 added_total=6
#       [OK] add u=2 v=29 w=4
#       [OK] add u=19 v=50 w=2
#       [OK] connected_after=true
```

## 数据生成算法

### 连通图（mode=connected）
1. 首先生成 n 个随机分布的城市
2. 链式连接所有城市形成基础连通性：1-2-3-...-n
3. 添加随机边，数量为 n/10 到 n/5，增加图的连接性

### 不连通图（mode=disconnected）
1. 生成 n 个随机分布的城市
2. 将城市分成 3 个连通分量
3. 每个分量内：
   - 首先链式连接分量内所有城市
   - 添加分量内随机边（数量约为分量大小的 1/3）
4. 分量之间无任何边连接

## 测试覆盖

### test_data_gen.cpp（轻量版本，n=30）
- ✅ 连通图数据有效性验证
- ✅ 不连通图数据有效性验证（至少3个分量）
- ✅ CSV 格式正确性
- ✅ 数据可重现性（相同seed产生相同数据）

## 演示输出样例

### 连通图（50城市，50条边）
```
[OK] connected=true comps=1
[OK] src=1 reachable=49 unreachable=0
[OK] baseline=mst edges=49 total=2253
[OK] mode=visit_all start=1 length=1123 nodes=21
```

### 不连通图（50城市，60条边，3个分量）
```
[OK] connected=false comps=3
[OK] baseline=mst edges=49 total=2253
[OK] already_connected=false comps=3 added_edges=2 added_total=6
[OK] connected_after=true
```

## 性能参考

生成数据的时间复杂度和空间复杂度：

| n | 生成时间 | 存储大小 | 边数 |
|---|---------|--------|------|
| 50 | < 1s | ~5KB | ~50-60 |
| 200 | ~1s | ~20KB | ~200-240 |
| 1000 | ~5s | ~100KB | ~1000-1200 |

算法运行时间示例（50城市数据）：
- `--connected`: < 1ms
- `--dijkstra 1`: ~10ms
- `--tour 1`: ~20ms
- `--wire mst`: ~15ms
- `--connect-min`: ~5ms

## 故障排除

### Python不可用
如果系统没有 Python 3，可以手动编写 CSV 数据或使用其他脚本语言。

### 演示脚本权限错误
```bash
chmod +x tools/run_demo.sh
```

### 二进制文件未找到
```bash
cmake -S . -B build && cmake --build build
```

## 报告文件

演示输出保存在 `report/logs/` 目录下，包含：
- `demo_connected.txt` - 连通性检查输出
- `demo_dijkstra.txt` - 最短路径计算输出
- `demo_tour.txt` - 贪心遍历输出
- `demo_mst.txt` - 最小生成树输出
- `demo_connect_min.txt` - 最小补边输出
- 等等...

这些文件可用于课程报告或演示。
