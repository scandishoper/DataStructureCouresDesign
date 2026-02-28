# 课程设计报告 - README

## 📖 报告内容

本目录包含数据结构课程设计（网络设计工程系统）的完整报告和素材。

### 核心文档

- **[REPORT.md](REPORT.md)** - 完整的课程设计报告（8000+ 字）
  - 课程设计目的与任务
  - 数据文件格式设计
  - 数据结构设计与选择理由
  - 系统功能模块
  - **5 个核心算法详解**（含复杂度分析）
  - 运行结果展示
  - 测试与验证
  - 总结与心得
  - 附录和参考

## 📁 目录结构

### snippets/ - 代码片段和规范摘录

| 文件 | 内容 | 来源 |
|------|------|------|
| `spec_excerpt.md` | SPEC.md 摘录（数据格式、输出格式、CLI） | SPEC.md §1-4 |
| `01_data_structures.md` | 数据结构定义（City, Edge, 各种 Result） | include/graph.h |
| `02_graph_interface.md` | Graph 类完整接口 | include/graph.h §68-130 |
| `03_storage_interface.md` | Storage 类接口 | include/storage.h |

### logs/ - 演示输出日志

| 文件 | 说明 |
|------|------|
| `demo_connected.txt` | 连通性检查（[OK] connected=true comps=1） |
| `demo_components_*.txt` | 连通分量分析 |
| `demo_dijkstra_*.txt` | 单源最短路径 Top 10 |
| `demo_tour_*.txt` | 启发式城市遍历 |
| `demo_mst_*.txt` | 最小生成树 MST |
| `demo_connect_min.txt` | 最小补边（不连通图） |

所有日志文件包含：
- 执行的完整命令
- 返回状态码
- 标准输出内容
- （如有错误）标准错误信息

### appendix/ - 附录资料

| 文件 | 内容 |
|------|------|
| `commands.md` | 编译、测试、数据生成、演示的完整命令参考 |

## 🚀 快速开始

### 1. 查看完整报告

```bash
# 在文本编辑器中打开
code report/REPORT.md

# 或从命令行预览
head -100 report/REPORT.md
```

### 2. 查看代码片段

```bash
# 查看所有代码片段
ls -lh report/snippets/

# 预览数据结构定义
head -50 report/snippets/01_data_structures.md
```

### 3. 查看演示输出

```bash
# 查看所有演示日志
ls -lh report/logs/

# 查看连通性检查结果
cat report/logs/demo_connected.txt

# 查看最短路径演示
cat report/logs/demo_dijkstra_connected.txt
```

### 4. 参考命令列表

```bash
# 查看完整命令参考
less report/appendix/commands.md
```

## 📊 报告核心内容一览

### 数据格式设计

**cities.csv** - 城市信息
```csv
id,name,x,y
1,Beijing,39.9,116.4
2,Shanghai,31.2,121.5
```

**edges.csv** - 网络边
```csv
from,to,cost
1,2,1200.5
2,3,1300.2
```

### 核心算法

| 算法 | 时间复杂度 | 空间复杂度 | 实现方式 |
|------|-----------|----------|--------|
| 连通性判断 | O(V+E) | O(V) | BFS 遍历 |
| 连通分量 | O(V+E) | O(V) | 多次 BFS |
| 最小补边 | O(k²log k + V·E) | O(V+E) | 分量图 + Prim MST |
| Dijkstra 最短路 | O((V+E)log V) | O(V) | 优先队列 |
| 贪心遍历 | O(V²+E) | O(V) | 启发式 + 种子 |
| MST (Prim) | O((V+E)log V) | O(V+E) | 优先队列 |

### 运行结果验证

✅ **编译**: 0 错误，0 警告  
✅ **测试**: 10/10 单元测试通过  
✅ **连通图**: comps = 1  
✅ **不连通图**: comps ≥ 3  
✅ **种子可重现**: 相同 seed → 相同数据

## 🔧 生成报告素材

若需要重新生成所有报告素材（代码片段、演示日志等）：

```bash
# 一键导出所有报告素材
python3 tools/export_report_inputs.py
```

自动执行：
1. 编译项目
2. 提取 SPEC.md 规范摘录
3. 从源代码提取关键代码片段
4. 运行演示脚本
5. 保存所有输出到 report/logs/
6. 生成命令参考

## 📚 参考文档

- **[SPEC.md](../SPEC.md)** - 数据格式和接口规范（冻结）
- **[AGENTS.md](../AGENTS.md)** - 项目开发规则
- **[DEMO_GUIDE.md](../DEMO_GUIDE.md)** - 工单 7 详细说明
- **[WORK_SUMMARY.md](../WORK_SUMMARY.md)** - 各工单总结

## ✅ 使用清单

- [ ] 阅读完整报告 `REPORT.md`
- [ ] 查看代码片段 `snippets/`
- [ ] 查看演示输出 `logs/`
- [ ] 参考命令列表 `appendix/commands.md`
- [ ] 根据需要调整报告内容（主要是"总结与心得"部分）
- [ ] 提交答辩

---

**报告完成日期**: 2026-03-01  
**项目状态**: ✅ 全部完成  
**编译状态**: ✅ 成功  
**测试状态**: ✅ 10/10 通过
