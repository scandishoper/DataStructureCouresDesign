# 编译、运行、测试、演示命令参考

## 1. 编译项目

### 标准编译
```bash
cmake -S . -B build
cmake --build build
```

### 清理并重新编译
```bash
rm -rf build
cmake -S . -B build
cmake --build build
```

## 2. 运行测试

### 运行所有测试
```bash
ctest --test-dir build
```

### 运行特定测试（verbose 模式）
```bash
ctest --test-dir build -R test_data_gen -V
```

### 运行单个测试（直接调用）
```bash
./build/test_version
./build/test_graph
./build/test_data_gen
```

## 3. 数据生成

### 生成连通图（50 城市，seed=42）
```bash
python3 tools/gen_data.py --n 50 --seed 42 --mode connected --out data_test
```

### 生成不连通图（50 城市，seed=43，3 个分量）
```bash
python3 tools/gen_data.py --n 50 --seed 43 --mode disconnected --out data_test_dis
```

### 生成大规模数据（200 城市）
```bash
python3 tools/gen_data.py --n 200 --seed 42 --mode connected --out data_big/connected
python3 tools/gen_data.py --n 200 --seed 43 --mode disconnected --out data_big/disconnected
```

### 查看数据生成帮助
```bash
python3 tools/gen_data.py --help
```

## 4. 演示与验证

### 运行完整演示脚本（生成所有报告日志）
```bash
bash tools/run_demo.sh
```

### 或运行导出脚本（推荐）
```bash
python3 tools/export_report_inputs.py
```

### 逐个运行演示命令

#### 4.1 版本查询
```bash
./build/netdesign --version
```
**预期输出**: `[OK] version=0.1`

#### 4.2 连通性检查
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --connected
```
**预期输出**: `[OK] connected=true comps=1`

#### 4.3 连通分量
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --components
```
**预期输出**: `[OK] comps=1`

#### 4.4 单源最短路径（Top 10）
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --dijkstra 1 --top 10
```
**预期输出**:
```
[OK] src=1 reachable=49 unreachable=0
[OK] to=2 dist=... path=1->...
...
```

#### 4.5 启发式遍历
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --tour 1 --seed 42
```
**预期输出**:
```
[OK] mode=visit_all start=1 length=... nodes=...
[OK] route=1->...
```

#### 4.6 最小生成树
```bash
./build/netdesign --load data_big/connected/cities.csv data_big/connected/edges.csv --wire mst
```
**预期输出**:
```
[OK] baseline=mst edges=49 total=...
[OK] mst u=1 v=2 w=...
...
```

#### 4.7 最小补边（不连通图）
```bash
./build/netdesign --load data_big/disconnected/cities.csv data_big/disconnected/edges.csv --connect-min
```
**预期输出**:
```
[OK] already_connected=false comps=3 added_edges=2 added_total=...
[OK] add u=... v=... w=...
```

## 5. 报告生成

### 一键生成所有报告素材
```bash
python3 tools/export_report_inputs.py
```

**生成的文件**:
- `report/snippets/spec_excerpt.md` - SPEC.md 摘录
- `report/snippets/01_data_structures.md` - 数据结构代码片段
- `report/snippets/02_graph_interface.md` - Graph 类接口片段
- `report/snippets/03_storage_interface.md` - Storage 类接口片段
- `report/logs/demo_*.txt` - 各个演示命令的输出

## 6. 文件夹结构

```
.
├── build/                    # CMake 输出目录
│   ├── CMakeFiles/
│   ├── netdesign            # 编译出的可执行文件
│   └── test_*               # 编译出的测试可执行文件
├── data_big/
│   ├── connected/           # 50-200 城市连通图数据
│   │   ├── cities.csv
│   │   └── edges.csv
│   └── disconnected/        # 50-200 城市不连通图数据
│       ├── cities.csv
│       └── edges.csv
├── report/                  # 课设报告目录
│   ├── logs/               # 演示命令输出
│   ├── snippets/           # 代码片段和规范摘录
│   ├── appendix/           # 附录
│   └── REPORT.md           # 最终报告（待编写）
├── tools/
│   ├── gen_data.py         # 数据生成脚本
│   ├── run_demo.sh         # 演示脚本
│   └── export_report_inputs.py  # 报告导出脚本（本脚本）
├── include/
│   ├── graph.h             # Graph 类定义
│   └── storage.h           # Storage 类定义
├── src/
│   ├── main.cpp            # CLI 主程序
│   ├── graph.cpp           # Graph 类实现
│   └── storage.cpp         # Storage 类实现
├── tests/
│   ├── test_*.cpp          # 单元测试
│   └── CMakeLists.txt
├── SPEC.md                 # 规范文档（冻结）
├── AGENTS.md               # 项目规则
├── CMakeLists.txt          # CMake 配置
└── ...
```

---

**最后更新**: 2026-03-01  
**生成工具**: `tools/export_report_inputs.py`
