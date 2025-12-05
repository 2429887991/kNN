#include <chrono>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <random>
#include <cmath>
#include "utils-basics.h"
#include "utils-eval.h"
#include "utils-matrices.h"
#include "sorting.h"
#include "distance.h"
using namespace std::chrono;
#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>
#include <atomic>
#include <unistd.h>
#include <iomanip>

class MemoryMonitor {
private:
    std::atomic<size_t> maxMemoryUsage;
    std::atomic<bool> monitoring;
    std::thread monitorThread;

    size_t getCurrentMemoryUsage() {
        std::ifstream status_file("/proc/self/status");
        std::string line;
        
        while (std::getline(status_file, line)) {
            if (line.find("VmRSS:") != std::string::npos) {
                size_t pos = line.find(":");
                if (pos != std::string::npos) {
                    std::string value = line.substr(pos + 1);
                    size_t kb = std::stoul(value);
                    return kb / 1024; // 转换为MB
                }
            }
        }
        return 0;
    }

    void monitorLoop() {
        while (monitoring) {
            size_t current = getCurrentMemoryUsage();
            size_t currentMax = maxMemoryUsage.load();
            
            if (current > currentMax) {
                maxMemoryUsage.store(current);

            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

public:
    MemoryMonitor() : maxMemoryUsage(0), monitoring(false) {}
    
    ~MemoryMonitor() {
        stop();
    }

    void start() {
        monitoring = true;
        monitorThread = std::thread(&MemoryMonitor::monitorLoop, this);
    }

    void stop() {
        monitoring = false;
        if (monitorThread.joinable()) {
            monitorThread.join();
        }
    }

    size_t getMaxMemoryUsage() {
        return maxMemoryUsage.load();
    }
};

void print_duration(std::chrono::steady_clock::time_point start, const char* msg) {
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << msg << " " << duration.count() << "ms\n";
}

// 生成随机向量，限制为两位小数
std::vector<double> generateRandomVector(size_t size, double minVal = -1.0, double maxVal = 1.0) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(minVal, maxVal);
    
    std::vector<double> result(size);
    for (size_t i = 0; i < size; ++i) {
        double value = dis(gen);
        // 限制为两位小数
        result[i] = std::round(value * 100.0) / 100.0;
    }
    return result;
}

// 将数据向量填充到指定大小（用0填充）
std::vector<double> padToSize(const std::vector<double>& input, size_t targetSize) {
    std::vector<double> result = input;
    if (result.size() < targetSize) {
        result.resize(targetSize, 0.0);
    }
    return result;
}

// 将查询向量重复指定次数，然后用0填充到128×128
std::vector<double> expandQueryToMatrix(const std::vector<double>& query, size_t repetitions, size_t targetTotalSize) {
    std::vector<double> result;
    result.reserve(targetTotalSize);
    
    // 重复指定次数
    for (size_t i = 0; i < repetitions; ++i) {
        result.insert(result.end(), query.begin(), query.end());
    }
    
    // 用0填充到目标大小
    if (result.size() < targetTotalSize) {
        result.resize(targetTotalSize, 0.0);
    }
    
    return result;
}

// 构建数据库：确保有128个数据点，每个数据点是128维
std::vector<double> buildDatabase(size_t dataSize, size_t vectorLength) {
    const size_t targetDataPoints = 128;  // 我们需要128个数据点
    const size_t targetVectorLength = 128; // 每个数据点应该是128维
    
    std::vector<double> database;
    database.reserve(targetDataPoints * targetVectorLength);
    
    // 生成实际数据点
    for (size_t i = 0; i < dataSize && i < targetDataPoints; ++i) {
        std::vector<double> dataPoint = generateRandomVector(vectorLength);
        // 确保每个数据点是128维
        if (dataPoint.size() < targetVectorLength) {
            dataPoint = padToSize(dataPoint, targetVectorLength);
        }
        database.insert(database.end(), dataPoint.begin(), dataPoint.end());
    }
    
    // 如果数据点数量不足128，用全零数据点填充
    if (dataSize < targetDataPoints) {
        std::vector<double> zeroDataPoint(targetVectorLength, 0.0);
        for (size_t i = dataSize; i < targetDataPoints; ++i) {
            database.insert(database.end(), zeroDataPoint.begin(), zeroDataPoint.end());
        }
    }
    
    return database;
}

// 解析命令行参数
bool parseCommandLineArgs(int argc, char* argv[], 
                         size_t& dataSize, 
                         size_t& vectorLength,
                         std::string& predictionsFile) {
    // 设置默认值
    dataSize = 128;      // 默认128个数据点
    vectorLength = 128;   // 默认向量维度128
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--data-size" && i + 1 < argc) {
            dataSize = std::stoul(argv[++i]);
        } else if (arg == "--k" && i + 1 < argc) {
            vectorLength = std::stoul(argv[++i]);
        } else if (arg == "--predictions" && i + 1 < argc) {
            predictionsFile = argv[++i];
        } else {
            std::cerr << "未知参数或参数值缺失: " << arg << std::endl;
            return false;
        }
    }

    // 检查必要的参数
    if (predictionsFile.empty()) {
        std::cerr << "错误：必须指定输出文件路径" << std::endl;
        return false;
    }

    return true;
}

int main(int argc, char* argv[])
{
    std::cout << std::fixed << std::setprecision(4);
    MemoryMonitor monitor;
    monitor.start();

    // 模拟内存分配
    std::vector<int*> memoryBlocks;
    for (int i = 0; i < 100; ++i) {
        int* block = new int[10000]; // 分配内存
        memoryBlocks.push_back(block);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    // 清理内存
    for (auto block : memoryBlocks) {
        delete[] block;
    }

    size_t dataSize;           // 数据库中的数据点数量
    size_t tt;       // 每个向量的维度
    std::string output_file;   // 输出文件路径

    // 解析命令行参数
    if (!parseCommandLineArgs(argc, argv, dataSize, tt, output_file)) {
        std::cerr << "用法: " << argv[0] 
                  << " [--data-size <数据点数量>] [--k <近邻超参数>] --predictions <输出文件路径>" 
                  << std::endl;
        std::cerr << "默认值: data-size=128, vector-length=128" << std::endl;
        return 1;
    }

    std::cout << "配置参数:" << std::endl;
    std::cout << "数据点数量: " << dataSize << std::endl;
    std::cout << "近邻超参数: " << tt << std::endl;
    std::cout << "输出文件: " << output_file << std::endl;

    auto start_time = steady_clock::now();

    // 生成随机查询向量
    std::vector<double> query = generateRandomVector(128);
    std::cout << "生成查询向量，维度: " << query.size() << std::endl;

    // 构建数据库
    std::vector<double> data = buildDatabase(dataSize, 128);
    std::cout << "生成数据库，包含 128 个数据点，每个128维，总维度: " << data.size() << std::endl;


    const size_t targetTotalSize = 128 * 128;
    query = expandQueryToMatrix(query, dataSize, targetTotalSize);
    

    
    std::cout << "查询向量扩展为 " << dataSize << " 次重复 + 0填充，总维度: " << query.size() << std::endl;
    std::cout << "tt: " << tt << std::endl;
    // std::cout << "query向量: " << query << std::endl;
    // std::cout << "数据库: " << data << std::endl;

////////////////////////////////////////////////////////////////////////
//                       Setting up CKKS scheme                       //
////////////////////////////////////////////////////////////////////////

    const size_t actualVectorLength = 128;  // 固定为128，因为目标大小是128 * 128
    const usint integralPrecision       = 1;
    const usint decimalPrecision        = 30;
    const usint multiplicativeDepth     = 23;
    const usint numSlots                = actualVectorLength * actualVectorLength;
    const bool enableBootstrap          = false;
    const usint ringDim                 = 32768;
    const bool verbose                  = true;

    CryptoContext<DCRTPoly> cryptoContext = generateCryptoContext(
        integralPrecision,
        decimalPrecision,
        multiplicativeDepth,
        numSlots,
        enableBootstrap,
        ringDim,
        verbose
    );

    // Generating public/private key pair, relinearization, and rotation keys
    std::vector<int32_t> indices = getRotationIndices(actualVectorLength);
    KeyPair<DCRTPoly> keyPair = keyGeneration(
        cryptoContext,
        indices,
        numSlots,
        enableBootstrap,
        verbose
    );

////////////////////////////////////////////////////////////////////////
//                      Encrypting input vector                       //
////////////////////////////////////////////////////////////////////////

    Ciphertext<DCRTPoly> queryC = cryptoContext->Encrypt(
        keyPair.publicKey,
        cryptoContext->MakeCKKSPackedPlaintext(query)
    );

    Ciphertext<DCRTPoly> dataC = cryptoContext->Encrypt(
        keyPair.publicKey,
        cryptoContext->MakeCKKSPackedPlaintext(data)
    );

    // std::cout<<query<<std::endl;
    // std::cout<<data<<std::endl;
////////////////////////////////////////////////////////////////////////
//                      Compute distances                             //
////////////////////////////////////////////////////////////////////////

    Ciphertext<DCRTPoly> Dis = distance(
        dataC,
        queryC,
        actualVectorLength,
        keyPair,
        cryptoContext
    );



    Ciphertext<DCRTPoly> resultC = sort(
        Dis,
        actualVectorLength,
        -1.0, 1.0,
        keyPair,
        cryptoContext,
        128-dataSize,
        tt
    );

    Ciphertext<DCRTPoly> resultCc;
    resultCc = resultC+resultC;

    Plaintext resultD;
    cryptoContext->Decrypt(keyPair.secretKey, resultC, &resultD);
    resultD->SetLength(actualVectorLength);
    std::vector<double> rD = resultD->GetRealPackedValue();
    
    // 输出结果到文件
    std::ofstream outfile(output_file);
    if (!outfile.is_open()) {
        std::cerr << "无法打开输出文件: " << output_file << std::endl;
        return 1;
    }
     
    std::vector<int> index(tt);
    // 修复：使用size_t类型避免符号比较警告
    for(size_t i = 0, j = 0; i < actualVectorLength && j < tt; i++) {
        if(round(rD[i]) == 1) {
            index[j] = static_cast<int>(i + 1);
            j++;
        }
    }

    std::string jsonStr = "{\"answer\":[";
    for (size_t i = 0; i < tt; ++i) {
        jsonStr += std::to_string(index[i]);
        if (i < tt-1) {
            jsonStr += ",";
        }
    }
    jsonStr += "]}";

    outfile << jsonStr << "\n";
    outfile.close();
    
    std::cout << "结果已保存到: " << output_file << std::endl;
    print_duration(start_time, "总执行时间:");

    monitor.stop();
    std::cout << "最大内存使用量: " << monitor.getMaxMemoryUsage() << " MB" << std::endl;
    return 0;
}