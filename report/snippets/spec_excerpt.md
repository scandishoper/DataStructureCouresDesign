# SPEC.md 摘录 - 文件格式、输出格式、CLI 用法

## 1. 输入数据格式规范

### 1.1 cities.csv

**格式**：CSV格式，逗号分隔

**字段定义**：
| 列号 | 字段名 | 类型 | 说明 | 约束 |
|------|--------|------|------|------|
| 1 | id | int | 城市唯一标识 | >= 1, 全文唯一 |
| 2 | name | string | 城市名称 | 非空, 长度 <= 50 |
| 3 | x | double | 横坐标 | 实数 |
| 4 | y | double | 纵坐标 | 实数 |

**示例**：
```csv
id,name,x,y
1,Beijing,39.9,116.4
2,Shanghai,31.2,121.5
3,Guangzhou,23.1,113.3
4,Chengdu,30.6,104.1
```

**约束**：
- 首行为列名，必须按顺序包含 `id,name,x,y`
- 数据行从第2行开始
- id值不允许重复
- name可包含空格和英文字母

---

### 1.2 edges.csv

**格式**：CSV格式，逗号分隔

**字段定义**：
| 列号 | 字段名 | 类型 | 说明 | 约束 |
|------|--------|------|------|------|
| 1 | from | int | 源城市id | 必须在cities中存在 |
| 2 | to | int | 目标城市id | 必须在cities中存在 |
| 3 | cost | double | 边权值（成本/距离） | > 0 |

**示例**：
```csv
from,to,cost
1,2,1200.5
2,3,1300.2
1,3,2100.8
3,4,1600.1
```

**约束**：
- 首行为列名，必须按顺序包含 `from,to,cost`
- 数据行从第2行开始
- 允许重边（同一对(from,to)的多条边）
- 允许自环
- 边是有向的

---


## 3. 输出格式规范（接口冻结）

### 3.1 成功输出格式

**一行格式**：
```
[OK] <输出内容>
```

**说明**：
- `[OK]` 为固定前缀
- 后跟单个空格
- 后跟算法输出结果

**示例**：
```
[OK] version=0.1
[OK] cities_loaded=4,edges_loaded=5
[OK] shortest_path=1->2->3,distance=2500.7
```

---

### 3.2 失败输出格式

**一行格式**：
```
[ERR:CODE] <错误说明>
```

**说明**：
- `[ERR:CODE]` 其中CODE为错误代码（无冒号，如ERR_FILE_NOT_FOUND）
- 后跟单个空格
- 后跟可选的错误说明（可为空）

**错误代码映射表**：
| 代码 | 整数值 | 说明 |
|------|--------|------|
| ERR_FILE_NOT_FOUND | 1 | 输入文件不存在 |
| ERR_INVALID_CSV | 2 | CSV格式错误（列数不符、数据类型错误等） |
| ERR_CITY_NOT_FOUND | 3 | 指定的城市id在图中不存在 |
| ERR_INVALID_PARAM | 4 | 命令行参数错误 |
| ERR_GRAPH_EMPTY | 5 | 图为空（无城市或无边） |
| ERR_UNKNOWN | 99 | 未预期的错误 |

**示例**：
```
[ERR:ERR_FILE_NOT_FOUND] cities.csv not found
[ERR:ERR_INVALID_CSV] row 5: invalid cost value
[ERR:ERR_CITY_NOT_FOUND] city id=999 does not exist
[ERR:ERR_GRAPH_EMPTY] no edges loaded
```

---

### 3.3 多行算法输出

若算法需输出多条结果（如路径序列、最小生成树等），采用以下格式：

**格式**：
```
[OK]
line1_output
line2_output
...
lineN_output
```

**说明**：
- 第一行输出 `[OK]`（单独一行，无后缀）
- 后续每行为一条结果，按定义的格式输出
- 若有多条结果，最后无空行

**示例（最小生成树）**：
```
[OK]
1,2,1200.5
2,3,1300.2
3,4,1600.1
```

**示例（路径输出）**：
```
[OK]
path=1->2->3,distance=2500.7
```

---


## 4. CLI 命令规范（接口冻结）

### 4.1 通用选项

```
netdesign [COMMAND] [OPTIONS]
```

**全局选项**：
| 选项 | 说明 | 示例 |
|------|------|------|
| `--version` | 显示版本 | `netdesign --version` |
| `--help` | 显示帮助信息 | `netdesign --help` |

---

### 4.2 Batch 模式（批处理模式）

**用途**：读取CSV文件，执行指定操作，输出结果。用于Golden测试对比。

**命令格式**：
```bash
netdesign batch \
  --cities <cities.csv> \
  --edges <edges.csv> \
  --action <action> \
  [--src <src_id>] \
  [--dst <dst_id>]
```

**参数说明**：
| 参数 | 必需 | 说明 | 示例 |
|------|------|------|------|
| `--cities` | 是 | 城市数据CSV文件路径 | `--cities data/cities.csv` |
| `--edges` | 是 | 边数据CSV文件路径 | `--edges data/edges.csv` |
| `--action` | 是 | 执行操作（见下表） | `--action shortest-path` |
| `--src` | 否 | 源点城市id（部分操作需要） | `--src 1` |
| `--dst` | 否 | 终点城市id（部分操作需要） | `--dst 3` |

**支持的 action（未来扩展）**：
| action | 说明 | 需要参数 | 输出示例 |
|--------|------|---------|---------|
| `load-check` | 加载并验证数据 | - | `[OK] cities_loaded=4,edges_loaded=5` |
| `shortest-path` | 求最短路径 | `--src` `--dst` | `[OK] path=1->2->3,distance=2500.7` |
| `mst` | 最小生成树 | - | `[OK]\n1,2,1200.5\n2,3,1300.2\n...` |

---

### 4.3 示例：Batch 模式使用

**示例 1：加载检查**
```bash
netdesign batch --cities cities.csv --edges edges.csv --action load-check
```

**输出**：
```
[OK] cities_loaded=4,edges_loaded=5
```

**示例 2：求最短路径**
```bash
netdesign batch --cities cities.csv --edges edges.csv --action shortest-path --src 1 --dst 4
```

**输出（成功）**：
```
[OK] path=1->3->4,distance=3701.0
```

**输出（失败）**：
```
[ERR:ERR_CITY_NOT_FOUND] city id=999 does not exist
```

---

