# Securify — Plugin-Based Security Tool Framework

## Proje Yapısı

```
OOPProjem/
│
├── Securify.sln          ← Visual Studio çift tıkla aç!
├── Securify.vcxproj      ← Proje konfigürasyonu
├── main.cpp              ← Ana program (giriş noktası)
│
├── src/
│   ├── IPlugin.h         ← Soyut Sınıf (Abstract Class)
│   ├── Plugins.h         ← 4 Plugin (Inheritance + Polymorphism)
│   └── PluginManager.h   ← Yönetici + Rapor Sınıfları
│
└── web/
    └── index.html        ← Web Arayüzü (tarayıcıda açılır)
```

## Visual Studio'da Açmak

1. `OOPProjem` klasörüne gir
2. **`Securify.sln`** dosyasına **çift tıkla**
3. Visual Studio açılır — sağ üstteki **Yeşil ▶ Oynat** tuşuna bas
4. Konsolda IP, URL ve şifre iste → gir → Enter
5. **Tarayıcı otomatik açılır**, sonuçları gösterir

## OOP Kavramları

| Kavram | Nerede? | Açıklama |
|--------|---------|----------|
| **Abstract Class** | `IPlugin` | 5 pure virtual method, doğrudan örneklenemez |
| **Inheritance** | 4 Plugin → IPlugin | PortScanner, SQLi, Password, XSS |
| **Polymorphism** | `PluginManager::RunAll()` | `plugin->Execute()` her plugin için farklı davranır |
| **Encapsulation** | Plugin sınıfları | `private` veri (pattern listesi, kara liste) |
| **SRP** | `ReportGenerator` | Sadece raporlama sorumluluğu |
| **unique_ptr** | `PluginManager` | Modern C++ bellek yönetimi |
