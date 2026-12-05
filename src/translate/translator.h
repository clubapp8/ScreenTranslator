#pragma once

#include "stfwd.h"

#include <QWidget>

class QWebEngineView;
class QTabWidget;
class QLineEdit;

class WebPage;

class Translator : public QWidget
{
  Q_OBJECT
public:
  Translator(Manager &manager, const Settings &settings);
  ~Translator();

  void translate(const TaskPtr &task);
  void updateSettings();
  void finish(const TaskPtr &task);

  // bring window to front (tray "Show translator")
  void showWindow();

  static QStringList availableTranslators(const QString &path);
  static QStringList availableLanguageNames();

protected:
  void timerEvent(QTimerEvent *event) override;
  void closeEvent(QCloseEvent *event) override;
  void changeEvent(QEvent *event) override;

private:
  WebPage *currentPage() const;
  void udpateCurrentPage();
  void updateUrl();
  void setPageLoadImages(bool isOn);
  void processQueue();
  void markTranslated(const TaskPtr &task);
  void createPage(const QString &scriptName, const QString &scriptText);
  void showDebugView();
  void applyWindowMode();
  void moveToBackground();
  void hideAway();
  void setWindowFlagIf(Qt::WindowType flag, bool on);

  Manager &manager_;
  const Settings &settings_;
  QWebEngineView *view_;
  std::unique_ptr<QWebEngineView> debugView_;
  QLineEdit *url_;
  QAction *loadImages_;
  QAction *showDebugAction_;
  QTabWidget *tabs_;
  std::vector<TaskPtr> queue_;
  std::map<QString, std::unique_ptr<WebPage>> pages_;
  quint16 debugPort_{0};
  bool isBackground_{true};
  bool isInvisible_{false};  // "closed": transparent, no taskbar button
};
