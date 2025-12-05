#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <iomanip>
#include <chrono>

class FvecsToTextConverter {
private:
    std::ifstream input_file_;
    std::ofstream output_file_;
    
public:
    // 构造函数：打开输入输出文件
    FvecsToTextConverter(const std::string& input_filename, const std::string& output_filename) {
        // 打开fvecs文件（二进制模式）
        input_file_.open(input_filename, std::ios::binary);
        if (!input_file_.is_open()) {
            throw std::runtime_error("无法打开输入文件: " + input_filename);
        }
        
        // 打开输出文本文件
        output_file_.open(output_filename);
        if (!output_file_.is_open()) {
            throw std::runtime_error("无法打开输出文件: " + output_filename);
        }
        
        std::cout << "成功打开文件: " << input_filename << " -> " << output_filename << std::endl;
    }
    
    // 转换主函数
    bool convert(int max_vectors = -1, int precision = 6) {
        auto start_time = std::chrono::high_resolution_clock::now();
        
        int vector_count = 0;
        int total_vectors = 0;
        
        std::cout << "开始转换fvecs文件..." << std::endl;
        
        // 设置输出精度
        output_file_ << std::fixed << std::setprecision(precision);
        
        while (input_file_ && (max_vectors == -1 || vector_count < max_vectors)) {
            // 读取向量维度
            int32_t dim;
            input_file_.read(reinterpret_cast<char*>(&dim), sizeof(dim));
            
            if (!input_file_ || dim <= 0) break;
            
            // 读取向量数据
            std::vector<float> vector(dim);
            input_file_.read(reinterpret_cast<char*>(vector.data()), dim * sizeof(float));
            
            if (!input_file_) break;
            
            // 写入向量到文本文件
            write_vector_to_text(vector, vector_count);
            
            vector_count++;
            total_vectors++;
            
            // 每1000个向量输出一次进度
            if (vector_count % 1000 == 0) {
                std::cout << "已转换 " << vector_count << " 个向量..." << std::endl;
            }
        }
        
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        std::cout << "转换完成！" << std::endl;
        std::cout << "总共转换了 " << total_vectors << " 个向量" << std::endl;
        std::cout << "耗时: " << duration.count() << " 毫秒" << std::endl;
        
        return total_vectors > 0;
    }
    
private:
    // 将单个向量写入文本文件
    void write_vector_to_text(const std::vector<float>& vector, int index) {
        // 可选：写入向量索引（注释行）
        // output_file_ << "# Vector " << index << " (dim=" << vector.size() << ")" << std::endl;
        
        // 写入向量数据
        for (size_t i = 0; i < vector.size(); ++i) {
            output_file_ << vector[i];
            if (i < vector.size() - 1) {
                output_file_ << " ";  // 用空格分隔数值
            }
        }
        output_file_ << std::endl;  // 每个向量一行
    }
    
public:
    ~FvecsToTextConverter() {
        if (input_file_.is_open()) {
            input_file_.close();
        }
        if (output_file_.is_open()) {
            output_file_.close();
        }
    }
};

// 简单的转换函数（一次性读取）
bool simple_convert(const std::string& input_file, const std::string& output_file, int max_vectors = -1) {
    std::ifstream in(input_file, std::ios::binary);
    std::ofstream out(output_file);
    
    if (!in.is_open() || !out.is_open()) {
        return false;
    }
    
    out << std::fixed << std::setprecision(6);
    
    int count = 0;
    while (in && (max_vectors == -1 || count < max_vectors)) {
        int32_t dim;
        in.read(reinterpret_cast<char*>(&dim), sizeof(dim));
        
        if (!in || dim <= 0) break;
        
        std::vector<float> vec(dim);
        in.read(reinterpret_cast<char*>(vec.data()), dim * sizeof(float));
        
        if (!in) break;
        
        for (int i = 0; i < dim; ++i) {
            out << vec[i];
            if (i < dim - 1) out << " ";
        }
        out << std::endl;
        
        count++;
    }
    
    std::cout << "简单转换完成，转换了 " << count << " 个向量" << std::endl;
    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "用法: " << argv[0] << " <输入fvecs文件> <输出文本文件> [最大向量数] [精度]" << std::endl;
        std::cout << "示例: " << argv[0] << " sift_base.fvecs sift_base.txt 1000 8" << std::endl;
        return 1;
    }
    
    std::string input_file = argv[1];
    std::string output_file = argv[2];
    int max_vectors = (argc > 3) ? std::stoi(argv[3]) : -1;  // -1表示转换所有向量
    int precision = (argc > 4) ? std::stoi(argv[4]) : 6;     // 默认精度6位小数
    
    try {
        // 使用方法1：使用类进行转换（推荐）
        FvecsToTextConverter converter(input_file, output_file);
        
        if (max_vectors != -1) {
            std::cout << "最大转换向量数: " << max_vectors << std::endl;
        }
        std::cout << "输出精度: " << precision << " 位小数" << std::endl;
        
        if (!converter.convert(max_vectors, precision)) {
            std::cerr << "转换失败！" << std::endl;
            return 1;
        }
        
        // 或者使用方法2：简单转换
        // simple_convert(input_file, output_file, max_vectors);
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "转换结果已保存到: " << output_file << std::endl;
    
    // 显示输出文件的前几行作为示例
    std::cout << "\n输出文件前3行示例:" << std::endl;
    std::ifstream sample(output_file);
    std::string line;
    for (int i = 0; i < 3 && std::getline(sample, line); ++i) {
        // 如果行太长，只显示前100个字符
        if (line.length() > 100) {
            line = line.substr(0, 100) + "...";
        }
        std::cout << "第" << (i+1) << "行: " << line << std::endl;
    }
    
    return 0;
}