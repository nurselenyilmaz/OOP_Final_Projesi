// ============================================================
// SECURIFY - Plugin-Based Security Tool Framework
// DERS  : Nesneye Yönelik Programlama (OOP)
// PROJE : Plugin tabanlı güvenlik tarama aracı
//
// OOP Kavramları:
//   - Soyut Sınıf (Abstract Class)     : IPlugin
//   - Miras Alma  (Inheritance)        : 4 Plugin -> IPlugin
//   - Çok Biçimlilik (Polymorphism)    : PluginManager::RunAll()
//   - Kapsülleme  (Encapsulation)      : private üyeler
//   - Tek Sorumluluk (SRP)             : ReportGenerator
// ============================================================

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <windows.h>

#include "src/IPlugin.h"
#include "src/Plugins.h"
#include "src/PluginManager.h"

#include <functional>
#include "src/WebServer.h"

// Tarama sonuçlarını JSON'a dönüştür ve HTML şablonuna gömüp string olarak döndür
std::string GenerateReportHtml(
    const std::vector<ScanResult>& results,
    const TargetInfo& target,
    const std::string& htmlTemplatePath)
{
    // Şablon HTML'i oku
    std::ifstream tmplFile(htmlTemplatePath);
    if (!tmplFile.is_open()) {
        return "<h1>[HATA] HTML sablonu acilamadi: " + htmlTemplatePath + "</h1>";
    }
    std::stringstream tmplBuf;
    tmplBuf << tmplFile.rdbuf();
    std::string html = tmplBuf.str();

    // JSON veriyi üret
    std::string jsonData = ReportGenerator::GenerateHTMLReport(results, target);

    // Şablondaki yer tutucuyu değiştir
    std::string placeholder = "/*__SCAN_DATA__*/";
    size_t pos = html.find(placeholder);
    if (pos != std::string::npos) {
        html.replace(pos, placeholder.length(), "var scanData = " + jsonData + ";");
    }

    return html;
}

int main() {
    // Konsol başlığı
    SetConsoleTitleA("Securify - Security Tool Framework");
    std::cout << "============================================\n";
    std::cout << "  SECURIFY - Plugin-Based Security Scanner \n";
    std::cout << "============================================\n\n";

    // 1. PluginManager oluştur ve eklentileri kaydet
    PluginManager manager;
    manager.RegisterPlugin(std::make_unique<InputValidatorPlugin>()); // Girdi doğrulama eklentisi (Yeni Eklendi)
    manager.RegisterPlugin(std::make_unique<PortScannerPlugin>());
    manager.RegisterPlugin(std::make_unique<SQLiDetectorPlugin>());
    manager.RegisterPlugin(std::make_unique<PasswordStrengthPlugin>());
    manager.RegisterPlugin(std::make_unique<XSSDetectorPlugin>());

    std::cout << "[+] " << manager.GetPluginCount() << " eklenti yuklendi.\n\n";

    // Proje klasörü yolunu belirle (çalışma dizini)
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    std::string exeDir = std::string(exePath);
    exeDir = exeDir.substr(0, exeDir.find_last_of("\\/"));

    std::string templatePath = exeDir + "\\web\\index.html";
    std::string inputPath    = exeDir + "\\web\\input.html";

    // Web Sunucusunu Başlat ve Tarayıcıdan Giriş Bekle
    std::cout << "[*] Konsol arayuzu devreden cikarildi. Gorsel Web Arayuzune geciliyor...\n";
    
    // Callback fonksiyonu: Web'den istek gelince tarama yapacak
    auto scanCallback = [&](const TargetInfo& target) -> std::string {
        std::cout << "\n[*] Web arayuzunden yeni tarama istegi alindi!\n";
        std::cout << "Hedef IP : " << target.ipAddress << "\n";
        std::cout << "Hedef URL: " << target.url << "\n";
        
        // Tüm eklentileri çalıştır (Polymorphism burada!)
        std::vector<ScanResult> results = manager.RunAll(target);
        std::cout << "[*] Tarama tamamlandi. " << results.size() << " sonuc elde edildi.\n\n";
        
        // Konsola yazdır (debug/fallback)
        ReportGenerator::PrintConsoleReport(results, target);
        
        // HTML kodunu oluştur ve sunucuya geri yolla (kullanıcıya gösterilecek)
        return GenerateReportHtml(results, target, templatePath);
    };

    // 8080 portunda sunucuyu başlat
    WebServer::Start(8080, inputPath, templatePath, scanCallback);

    return 0;
}
