#!/bin/bash
# Demo runner: 执行各种图算法演示并保存输出

set -e

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BINARY="${PROJECT_DIR}/build/netdesign"
REPORT_DIR="${PROJECT_DIR}/report/logs"
DATA_DIR="${PROJECT_DIR}/data_big"

# 检查二进制文件是否存在
if [ ! -f "$BINARY" ]; then
    echo "[ERROR] Binary not found at $BINARY"
    echo "Please run: cmake -S . -B build && cmake --build build"
    exit 1
fi

# 创建报告目录
mkdir -p "$REPORT_DIR"

echo "[*] Starting demo runs..."
echo ""

# ============================================================================
# 演示1：连通图数据
# ============================================================================
echo "[*] Demo 1: Connected Graph (200 cities)"
echo "    Generating data..."

python3 "${PROJECT_DIR}/tools/gen_data.py" \
    --n 200 \
    --seed 42 \
    --mode connected \
    --out "${DATA_DIR}/connected"

CITIES_CONNECTED="${DATA_DIR}/connected/cities.csv"
EDGES_CONNECTED="${DATA_DIR}/connected/edges.csv"

echo ""
echo "    Running tests..."

# Test: --connected
echo "[*] Test: --connected"
"$BINARY" --load "$CITIES_CONNECTED" "$EDGES_CONNECTED" --connected \
    | tee "${REPORT_DIR}/demo_connected_1.txt"

# Test: --components
echo "[*] Test: --components (first 5 lines)"
"$BINARY" --load "$CITIES_CONNECTED" "$EDGES_CONNECTED" --components \
    | head -5 | tee "${REPORT_DIR}/demo_components_1.txt"

# Test: --dijkstra
echo "[*] Test: --dijkstra 1 --top 10"
"$BINARY" --load "$CITIES_CONNECTED" "$EDGES_CONNECTED" --dijkstra 1 --top 10 \
    | tee "${REPORT_DIR}/demo_dijkstra_connected.txt"

# Test: --tour
echo "[*] Test: --tour 1 --seed 42"
"$BINARY" --load "$CITIES_CONNECTED" "$EDGES_CONNECTED" --tour 1 --seed 42 \
    | tee "${REPORT_DIR}/demo_tour_connected.txt"

# Test: --wire mst
echo "[*] Test: --wire mst (first 10 lines)"
"$BINARY" --load "$CITIES_CONNECTED" "$EDGES_CONNECTED" --wire mst \
    | head -10 | tee "${REPORT_DIR}/demo_mst_connected.txt"

echo ""
echo "[OK] Connected graph demo complete"
echo ""

# ============================================================================
# 演示2：不连通图数据
# ============================================================================
echo "[*] Demo 2: Disconnected Graph (200 cities)"
echo "    Generating data..."

python3 "${PROJECT_DIR}/tools/gen_data.py" \
    --n 200 \
    --seed 43 \
    --mode disconnected \
    --out "${DATA_DIR}/disconnected"

CITIES_DISCONNECTED="${DATA_DIR}/disconnected/cities.csv"
EDGES_DISCONNECTED="${DATA_DIR}/disconnected/edges.csv"

echo ""
echo "    Running tests..."

# Test: --connected
echo "[*] Test: --connected"
"$BINARY" --load "$CITIES_DISCONNECTED" "$EDGES_DISCONNECTED" --connected \
    | tee "${REPORT_DIR}/demo_connected_2.txt"

# Test: --components
echo "[*] Test: --components (first 10 lines)"
"$BINARY" --load "$CITIES_DISCONNECTED" "$EDGES_DISCONNECTED" --components \
    | head -10 | tee "${REPORT_DIR}/demo_components_2.txt"

# Test: --connect-min
echo "[*] Test: --connect-min"
"$BINARY" --load "$CITIES_DISCONNECTED" "$EDGES_DISCONNECTED" --connect-min \
    | head -20 | tee "${REPORT_DIR}/demo_connect_min.txt"

# Test: --dijkstra
echo "[*] Test: --dijkstra 1 --top 10"
"$BINARY" --load "$CITIES_DISCONNECTED" "$EDGES_DISCONNECTED" --dijkstra 1 --top 10 \
    | tee "${REPORT_DIR}/demo_dijkstra_disconnected.txt"

# Test: --tour
echo "[*] Test: --tour 1 --seed 42"
"$BINARY" --load "$CITIES_DISCONNECTED" "$EDGES_DISCONNECTED" --tour 1 --seed 42 \
    | tee "${REPORT_DIR}/demo_tour_disconnected.txt"

# Test: --wire mst
echo "[*] Test: --wire mst (first 10 lines)"
"$BINARY" --load "$CITIES_DISCONNECTED" "$EDGES_DISCONNECTED" --wire mst \
    | head -10 | tee "${REPORT_DIR}/demo_mst_disconnected.txt"

echo ""
echo "[OK] Disconnected graph demo complete"
echo ""

# ============================================================================
# 汇总
# ============================================================================
echo "[OK] All demos completed successfully!"
echo ""
echo "Report files saved to: $REPORT_DIR"
ls -lh "$REPORT_DIR"/*.txt 2>/dev/null | awk '{print "    " $9 " (" $5 ")"}'

echo ""
echo "Summary:"
echo "  - Connected graph:    $CITIES_CONNECTED ($(wc -l < "$CITIES_CONNECTED") lines)"
echo "  - Connected edges:    $EDGES_CONNECTED ($(wc -l < "$EDGES_CONNECTED") lines)"
echo "  - Disconnected graph: $CITIES_DISCONNECTED ($(wc -l < "$CITIES_DISCONNECTED") lines)"
echo "  - Disconnected edges: $EDGES_DISCONNECTED ($(wc -l < "$EDGES_DISCONNECTED") lines)"
