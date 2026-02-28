#!/usr/bin/env python3
"""
数据生成器：生成大规模图数据用于演示和测试
"""

import argparse
import random
import math
import os
from pathlib import Path


def generate_cities(n, seed, mode):
    """生成城市坐标数据"""
    random.seed(seed)
    cities = []
    
    # 生成 n 个随机城市位置（归一化到 [0, 100] 范围）
    for i in range(1, n + 1):
        x = random.uniform(0, 100)
        y = random.uniform(0, 100)
        name = f"City{i:04d}"
        desc = f"Generated city {i}"
        cities.append({
            'id': i,
            'name': name,
            'x': x,
            'y': y,
            'desc': desc
        })
    
    return cities


def euclidean_distance(x1, y1, x2, y2):
    """计算欧式距离"""
    return math.sqrt((x2 - x1) ** 2 + (y2 - y1) ** 2)


def generate_edges_connected(cities, seed):
    """
    生成连通图的边：
    1. 先用链式连接所有城市（保证连通）
    2. 再加随机边增加连接性
    """
    random.seed(seed)
    edges = set()
    
    # 步骤1：链式连接 1-2-3-...-n
    for i in range(len(cities) - 1):
        u = cities[i]['id']
        v = cities[i + 1]['id']
        edges.add((min(u, v), max(u, v)))
    
    # 步骤2：加随机边（约总边数的 10%-20%）
    target_edges = len(cities) + random.randint(
        len(cities) // 10,
        len(cities) // 5
    )
    
    while len(edges) < target_edges:
        u = random.randint(1, len(cities))
        v = random.randint(1, len(cities))
        
        if u != v:
            edges.add((min(u, v), max(u, v)))
    
    return [(u, v) for u, v in edges]


def generate_edges_disconnected(cities, seed, num_components=3):
    """
    生成不连通图的边：
    1. 将城市分成 num_components 个组
    2. 每组内链式连接
    3. 不同组之间无边
    """
    random.seed(seed)
    edges = set()
    n = len(cities)
    
    # 将城市分成 num_components 组
    group_size = n // num_components
    groups = []
    for i in range(num_components):
        start = i * group_size
        end = start + group_size if i < num_components - 1 else n
        groups.append(list(range(start, end)))
    
    # 每组内链式连接
    for group in groups:
        for i in range(len(group) - 1):
            u = cities[group[i]]['id']
            v = cities[group[i + 1]]['id']
            edges.add((min(u, v), max(u, v)))
        
        # 每组内加几条随机边
        for _ in range(len(group) // 3):
            u_idx = random.choice(group)
            v_idx = random.choice(group)
            if u_idx != v_idx:
                u = cities[u_idx]['id']
                v = cities[v_idx]['id']
                edges.add((min(u, v), max(u, v)))
    
    return [(u, v) for u, v in edges]


def save_cities(cities, filepath):
    """保存城市数据到CSV"""
    with open(filepath, 'w') as f:
        # 写入header
        f.write("id,name,x,y,desc\n")
        
        # 写入数据
        for city in cities:
            f.write(f"{city['id']},{city['name']},{city['x']:.6f},{city['y']:.6f},{city['desc']}\n")


def save_edges(edges, filepath):
    """保存边数据到CSV"""
    with open(filepath, 'w') as f:
        # 写入header
        f.write("from,to\n")
        
        # 写入数据（有向：from->to）
        for u, v in edges:
            f.write(f"{u},{v}\n")


def main():
    parser = argparse.ArgumentParser(
        description="Generate large-scale graph data for demonstration"
    )
    parser.add_argument('--n', type=int, default=200,
                       help='Number of cities (default: 200)')
    parser.add_argument('--seed', type=int, default=42,
                       help='Random seed (default: 42)')
    parser.add_argument('--mode', choices=['connected', 'disconnected'],
                       default='connected',
                       help='Graph mode (default: connected)')
    parser.add_argument('--out', type=str, default='data_gen',
                       help='Output directory (default: data_gen)')
    
    args = parser.parse_args()
    
    # 创建输出目录
    Path(args.out).mkdir(parents=True, exist_ok=True)
    
    print(f"[*] Generating {args.n} cities with seed={args.seed}, mode={args.mode}")
    
    # 生成城市
    cities = generate_cities(args.n, args.seed, args.mode)
    print(f"[OK] Generated {len(cities)} cities")
    
    # 生成边
    if args.mode == 'connected':
        edges = generate_edges_connected(cities, args.seed)
    else:  # disconnected
        edges = generate_edges_disconnected(cities, args.seed, num_components=3)
    
    print(f"[OK] Generated {len(edges)} edges")
    
    # 保存文件
    cities_file = os.path.join(args.out, 'cities.csv')
    edges_file = os.path.join(args.out, 'edges.csv')
    
    save_cities(cities, cities_file)
    print(f"[OK] Saved cities to {cities_file}")
    
    save_edges(edges, edges_file)
    print(f"[OK] Saved edges to {edges_file}")
    
    print(f"\n[OK] Data generation complete!")
    print(f"    Cities: {cities_file}")
    print(f"    Edges:  {edges_file}")


if __name__ == '__main__':
    main()
