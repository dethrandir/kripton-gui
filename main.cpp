#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QClipboard>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QIcon>
#include "libs/kripton-core/include/KriptonCore.hpp"


class PasswordUtils : public QObject {
    Q_OBJECT;

public:
    explicit PasswordUtils(QObject *parent = nullptr) : QObject(parent) {}
    const std::map<int, QString> entropyLevels = {
        {1, "Very low"},
        {2, "Low"},
        {3, "Medium"},
        {4, "High"},
        {5, "Very high"}
    };

    Q_INVOKABLE QString GetPassword(int length, bool enableLowercase, bool enableUppercase, bool enableNumbers, bool enableSymbols) {
        KriptonCore::KriptonCore::Preferences prefs;

        //to prevent crash
        if(!(enableLowercase || enableUppercase || enableNumbers || enableSymbols)) {
            return QString("You must select a charset!");
        }

        prefs.passwordLength = length;
        prefs.enableLowercase = enableLowercase;
        prefs.enableUppercase = enableUppercase;
        prefs.enableNumbers = enableNumbers;
        prefs.enableSymbols = enableSymbols;
        prefs.enforceSelectedCharsets = true;

        QString password = QString::fromStdString(KriptonCore::KriptonCore::generatePassword(prefs));
        return password;
    }

    Q_INVOKABLE double GetEntropy(const QString &str) {
        return KriptonCore::KriptonCore::calculateEntropy(str.toStdString());
    }

    Q_INVOKABLE QString GetEntropyLevel(const double entropy) {
        int level = KriptonCore::KriptonCore::calculateEntropySecurityLevel(entropy);
        auto it = entropyLevels.find(level);
        if (it != entropyLevels.end()) {
            return it->second;
        }
        return ""; // Veya "Unknown"
    }
};

class CopyUtils : public QObject {
    Q_OBJECT;

public:
    explicit CopyUtils(QObject *parent = nullptr) : QObject(parent) {}

    Q_INVOKABLE void CopyToClipboard(const QString &str) {
        QClipboard *clipboard = QGuiApplication::clipboard();

        clipboard->setText(str);
    }
};

int main(int argc, char *argv[])
{

    QGuiApplication app(argc, argv);
    app.setWindowIcon(QIcon("qrc:/icons/kriptongui.png"));
    QQuickStyle::setStyle("Material");

    PasswordUtils passwordUtils;
    CopyUtils copyUtils;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("passwordUtils", &passwordUtils);
    engine.rootContext()->setContextProperty("copyUtils", &copyUtils);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("KriptonGui", "Main");

    return app.exec();
}

#include "main.moc"
