#!/usr/bin/env python3
"""
export_report_inputs.py - 课设报告素材导出脚本

目的：从 SPEC.md、源代码和演示输出中提取素材，生成报告附录内容
"""

import os
import subprocess
import sys
from pathlib import Path

# 项目根目录
PROJECT_ROOT = Path(__file__).parent.parent
SPEC_FILE = PROJECT_ROOT / "SPEC.md"
REPORT_DIR = PROJECT_ROOT / "report"
SNIPPETS_DIR = REPORT_DIR / "snippets"
LOGS_DIR = REPORT_DIR / "logs"
APPENDIX_DIR = REPORT_DIR / "appendix"

def ensure_dirs():
    """创建所需目录"""
    for d in [SNIPPETS_DIR, LOGS_DIR, APPENDIX_DIR]:
        d.mkdir(parents=True, exist_ok=True)

def extract_spec_excerpt():
    """从 SPEC.md 中提取关键部分"""
    print("[*] 提取 SPEC.md 规范...")
    
    if not SPEC_FILE.exists():
        print(f"[!] {SPEC_FILE} 不存在")
        return
    
    with open(SPEC_FILE, 'r', encoding='utf-8') as f:
        content = f.read()
    
    # 提取关键部分
    excerpt = []
    excerpt.append("# SPEC.md 摘录 - 文件格式、输出格式、CLI 用法\n")
    
    # 1. 数据文件格式
    start = content.find("## 1. 输入数据格式规范")
    end = content.find("## 2. 核心数据结构")
    if start != -1 and end != -1:
        excerpt.append(content[start:end])
    
    # 2. 输出格式规范
    start = content.find("## 3. 输出格式规范")
    end = content.find("## 4. CLI 命令规范")
    if start != -1 and end != -1:
        excerpt.append(content[start:end])
    
    # 3. CLI 命令规范
    start = content.find("## 4. CLI 命令规范")
    end = content.find("## 5. 错误处理")
    if start != -1 and end != -1:
        excerpt.append(content[start:end])
    
    output_file = SNIPPETS_DIR / "spec_excerpt.md"
    with open(output_file, 'w', encoding='utf-8') as f:
        f.write('\n'.join(excerpt))
    
    print(f"[OK] 保存到 {output_file}")

def extract_code_snippets():
    """从源代码中提取关键片段"""
    print("[*] 提取源代码片段...")
    
    snippets = {
        # 1. 数据结构定义
        "01_data_structures.md": [
            ("include/graph.h", 8, 42, "核心数据结构（Status、City、Edge）"),
            ("include/graph.h", 43, 65, "高级结果结构（ConnectResult、DijkstraResult、TourResult、MSTResult）"),
        ],
        # 2. Graph 类接口
        "02_graph_interface.md": [
            ("include/graph.h", 68, 130, "Graph 类完整接口"),
        ],
        # 3. Storage 接口
        "03_storage_interface.md": [
            ("include/storage.h", 1, 90, "Storage 类接口"),
        ],
    }
    
    for output_name, specs in snippets.items():
        content = []
        content.append(f"# 代码片段：{output_name.replace('.md', '')}\n")
        
        for file_path, start_line, end_line, desc in specs:
            full_path = PROJECT_ROOT / file_path
            if not full_path.exists():
                print(f"[!] {file_path} 不存在")
                continue
            
            with open(full_path, 'r', encoding='utf-8') as f:
                lines = f.readlines()
            
            # 1-indexed to 0-indexed
            snippet = ''.join(lines[start_line-1:end_line])
            
            content.append(f"## {desc}\n")
            content.append(f"**文件**: `{file_path}` 第 {start_line}-{end_line} 行\n")
            content.append("```cpp\n")
            content.append(snippet)
            content.append("```\n\n")
        
        output_file = SNIPPETS_DIR / output_name
        with open(output_file, 'w', encoding='utf-8') as f:
            f.write('\n'.join(content))
        
        print(f"[OK] 保存到 {output_file}")

def run_demo():
    """运行演示并保存输出"""
    print("[*] 运行演示命令...")
    
    # 先编译
    print("[*] 编译项目...")
    result = subprocess.run(
        ["bash", "-c", "cd {} && cmake -S . -B build && cmake --build build".format(PROJECT_ROOT)],
        capture_output=True,
        text=True
    )
    if result.returncode != 0:
        print(f"[!] 编译失败:\n{result.stderr}")
        return
    print("[OK] 编译成功")
    
    # 检查是否存在 run_demo.sh
    demo_script = PROJECT_ROOT / "tools" / "run_demo.sh"
    if demo_script.exists():
        print(f"[*] 运行 {demo_script}...")
        result = subprocess.run(
            ["bash", str(demo_script)],
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            timeout=60
        )
        if result.returncode == 0:
            print("[OK] 演示脚本执行成功")
            return
        else:
            print(f"[!] 演示脚本执行失败:\n{result.stderr}")
    
    # 否则手动运行关键命令
    print("[*] 运行关键演示命令...")
    
    commands = [
        ("version", ["./build/netdesign", "--version"]),
        ("connected", ["./build/netdesign", "--load", "data_big/connected/cities.csv", 
                       "data_big/connected/edges.csv", "--connected"]),
        ("components", ["./build/netdesign", "--load", "data_big/connected/cities.csv", 
                        "data_big/connected/edges.csv", "--components"]),
        ("dijkstra", ["./build/netdesign", "--load", "data_big/connected/cities.csv",
                     "data_big/connected/edges.csv", "--dijkstra", "1", "--top", "10"]),
        ("tour", ["./build/netdesign", "--load", "data_big/connected/cities.csv",
                 "data_big/connected/edges.csv", "--tour", "1", "--seed", "42"]),
        ("mst", ["./build/netdesign", "--load", "data_big/connected/cities.csv",
                "data_big/connected/edges.csv", "--wire", "mst"]),
        ("connect-min", ["./build/netdesign", "--load", "data_big/disconnected/cities.csv",
                        "data_big/disconnected/edges.csv", "--connect-min"]),
    ]
    
    for name, cmd in commands:
        print(f"[*] 运行: {' '.join(cmd)}")
        result = subprocess.run(
            cmd,
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            timeout=10
        )
        
        log_file = LOGS_DIR / f"demo_{name}.txt"
        with open(log_file, 'w', encoding='utf-8') as f:
            f.write(f"命令: {' '.join(cmd)}\n")
            f.write(f"状态码: {result.returncode}\n")
            f.write(f"\n=== 标准输出 ===\n{result.stdout}\n")
            if result.stderr:
                f.write(f"\n=== 标准错误 ===\n{result.stderr}\n")
        
        if result.returncode == 0:
            print(f"[OK] 保存输出到 {log_file}")
        else:
            print(f"[!] 命令失败 (code {result.returncode})")

def generate_commands_md():
    """生成命令参考文档"""
    print("[*] 生成命令参考...")
    
    content = """# 编译、运行、测试、演示命令参考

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
"""
    
    output_file = APPENDIX_DIR / "commands.md"
    with open(output_file, 'w', encoding='utf-8') as f:
        f.write(content)
    
    print(f"[OK] 保存到 {output_file}")

def main():
    """主程序"""
    print("═" * 70)
    print("课设报告素材导出工具 (export_report_inputs.py)")
    print("═" * 70)
    
    ensure_dirs()
    print("[OK] 目录结构准备完毕\n")
    
    extract_spec_excerpt()
    print()
    
    extract_code_snippets()
    print()
    
    run_demo()
    print()
    
    generate_commands_md()
    print()
    
    print("═" * 70)
    print("✅ 报告素材导出完成！")
    print("═" * 70)
    print("\n生成的文件:")
    print("  📄 report/snippets/spec_excerpt.md")
    print("  📄 report/snippets/01_data_structures.md")
    print("  📄 report/snippets/02_graph_interface.md")
    print("  📄 report/snippets/03_storage_interface.md")
    print("  📄 report/appendix/commands.md")
    print("  📊 report/logs/demo_*.txt (多个演示输出文件)")
    print("\n下一步:")
    print("  1. 查看 report/snippets/ 中的代码片段")
    print("  2. 查看 report/logs/ 中的演示输出")
    print("  3. 参考 report/appendix/commands.md 编写报告")
    print("  4. 编写 report/REPORT.md 最终报告")
    print()

if __name__ == "__main__":
    try:
        main()
    except Exception as e:
        print(f"[ERR] {e}")
        sys.exit(1)
