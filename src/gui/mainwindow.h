// mainwindow.h - jendela utama (GUI) Sistem Aspirasi Mahasiswa
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QCloseEvent;
class QComboBox;
class QGroupBox;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QTableWidget;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(bool dataDimuat, QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onKirim();
    void onPilihanMasalahBerubah();
    void onLoginAdmin();
    void onKunciAdmin();
    void onProsesTop3();
    void onTutupSemester();

private:
    // pembuat tab
    QWidget *buatTabFormulir();
    QWidget *buatTabMasalah();
    QWidget *buatTabPemilih();
    QWidget *buatTabLaporan();
    QWidget *buatTabAdmin();

    // penyegar tampilan (dipanggil setiap data berubah)
    void refreshSemua();
    void refreshComboMasalah();
    void refreshTabelMasalah();
    void refreshTabelPemilih();
    void refreshLaporan();
    void refreshAdmin();
    void filterPemilih();

    // --- tab Formulir ---
    QLineEdit *editNama = nullptr;
    QLineEdit *editNim = nullptr;
    QLineEdit *editFakultas = nullptr;
    QLineEdit *editJurusan = nullptr;
    QComboBox *comboMasalah = nullptr;
    QGroupBox *groupBaru = nullptr;
    QComboBox *comboKelompokBaru = nullptr;
    QLineEdit *editMasalahBaru = nullptr;
    QPlainTextEdit *editKeterangan = nullptr;

    // --- tab Daftar Masalah ---
    QComboBox *comboFilter = nullptr;
    QTableWidget *tabelMasalah = nullptr;

    // --- tab Daftar Pemilih ---
    QLineEdit *editCari = nullptr;
    QTableWidget *tabelPemilih = nullptr;

    // --- tab Laporan ---
    QPlainTextEdit *textLaporan = nullptr;

    // --- tab Admin ---
    QLineEdit *editPin = nullptr;
    QLabel *labelAdmin = nullptr;
    QGroupBox *groupPanelAdmin = nullptr;
    QComboBox *comboSemester = nullptr;
    QPlainTextEdit *textHasilAdmin = nullptr;
};

#endif // MAINWINDOW_H
