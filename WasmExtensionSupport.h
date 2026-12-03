#ifndef WASMEXTENSIONSUPPORT_H
#define WASMEXTENSIONSUPPORT_H

#include <QObject>

// WebAssembly extension support. WASM is supported by the Chromium engine;
class WasmExtensionSupport : public QObject
{
    Q_OBJECT

public:
    explicit WasmExtensionSupport(QObject *parent = nullptr);
    ~WasmExtensionSupport() override;

    Q_INVOKABLE bool isSupported() const;
};

#endif // WASMEXTENSIONSUPPORT_H
