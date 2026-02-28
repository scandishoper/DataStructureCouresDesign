#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <vector>

// 存储错误码（针对 storage 模块）
enum class StorageError {
    OK = 0,
    ERR_IO = 1,              // 文件打不开或写入失败
    ERR_DUP_CITY = 2,        // 城市ID重复
    ERR_EDGE_BAD_ENDPOINT = 3,  // 边的端点城市不存在
    ERR_EDGE_INVALID = 4,    // 自环或重边
    ERR_PARSE = 5            // CSV解析错误
};

// 错误信息（包含行号）
struct StorageErrorInfo {
    StorageError error;
    std::string message;
    int lineNumber;  // 0 表示错误不关联行号
};

// 城市数据结构（用于存储，扩展desc字段）
struct CityData {
    int id;
    std::string name;
    double x;
    double y;
    std::string desc;  // 可选描述
};

// 边数据结构（简化版，仅u_id, v_id）
struct EdgeData {
    int u_id;
    int v_id;
};

// 存储管理类
class Storage {
public:
    Storage();
    ~Storage();

    /**
     * 从CSV文件加载城市数据
     * @param path cities.csv 文件路径
     * @return 错误信息（包含行号）
     * 
     * CSV格式: id,name,x,y[,desc]
     * - 支持 # 开头的注释行
     * - 首行若为表头则跳过
     * - desc 字段可选，可为空
     */
    StorageErrorInfo loadCities(const std::string& path);

    /**
     * 从CSV文件加载边数据
     * @param path edges.csv 文件路径
     * @return 错误信息（包含行号）
     * 
     * CSV格式: u_id,v_id
     * - 支持 # 开头的注释行
     * - 首行若为表头则跳过
     * - 检验：端点存在、非自环、非重边
     */
    StorageErrorInfo loadEdges(const std::string& path);

    /**
     * 保存城市数据到CSV文件
     * @param path 输出文件路径
     * @return 错误信息
     */
    StorageErrorInfo saveCities(const std::string& path) const;

    /**
     * 保存边数据到CSV文件
     * @param path 输出文件路径
     * @return 错误信息
     */
    StorageErrorInfo saveEdges(const std::string& path) const;

    // 查询接口
    int getCityCount() const;
    int getEdgeCount() const;
    const std::vector<CityData>& getCities() const;
    const std::vector<EdgeData>& getEdges() const;

    // 清空数据
    void clear();

private:
    std::vector<CityData> cities_;
    std::vector<EdgeData> edges_;
};

#endif // STORAGE_H
