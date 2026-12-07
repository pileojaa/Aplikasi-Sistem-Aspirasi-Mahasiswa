// mainwindow.cpp - tampilan GUI. Semua logika dipanggil dari modul non-GUI
// (aspirasi.h, masalah.h, validasi.h, penyimpanan.h, utilitas.h).
#include "gui/mainwindow.h"

#include <string>

#include <QApplication>
#include <QCloseEvent>
#include <QComboBox>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QStatusBar>
#include <QStyle>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>

#include "logika/data.h"
#include "logika/aspirasi.h"
#include "logika/masalah.h"
#include "logika/penyimpanan.h"
#include "logika/utilitas.h"

// ==========================================
// TEMA: ubah nilai di sini, seluruh tampilan ikut berubah
// ==========================================
static const QHash<QString, QString> TEMA = {
    {"primer",      "#2563eb"},
    {"primerGelap", "#1d4ed8"},
    {"primerMuda",  "#dbeafe"},
    {"bahaya",      "#dc2626"},
    {"bahayaGelap", "#b91c1c"},
    {"sukses",      "#16a34a"},
    {"latar",       "#f3f4f6"},
    {"permukaan",   "#ffffff"},
    {"garis",       "#d1d5db"},
    {"teks",        "#111827"},
    {"teksRedup",   "#6b7280"},
    {"radius",      "6px"},
    {"font",        "13px"},
    };

// Stylesheet global. Pakai @{nama} untuk memanggil variabel TEMA.
static QString buatStyleSheet()
{
    QString qss = R"QSS(
QWidget { background-color: @{latar}; color: @{teks}; font-size: @{font}; }
QLabel  { background: transparent; }
QWidget:disabled { color: @{teksRedup}; }

QLineEdit, QPlainTextEdit, QComboBox {
    background-color: @{permukaan};
    border: 1px solid @{garis};
    border-radius: @{radius};
    padding: 6px 10px;
    selection-background-color: @{primer};
    selection-color: white;
}
QLineEdit:focus, QPlainTextEdit:focus, QComboBox:focus { border: 1px solid @{primer}; }
QComboBox::drop-down { border: none; width: 24px; }
QComboBox QAbstractItemView {
    background-color: @{permukaan};
    border: 1px solid @{garis};
    selection-background-color: @{primerMuda};
    selection-color: @{teks};
}

QPushButton {
    background-color: @{primer}; color: white; border: none;
    border-radius: @{radius}; padding: 8px 18px; font-weight: 600;
}
QPushButton:hover    { background-color: @{primerGelap}; }
QPushButton:disabled { background-color: @{garis}; color: @{teksRedup}; }
QPushButton[kelas="sekunder"] {
    background-color: @{permukaan}; color: @{teks}; border: 1px solid @{garis};
}
QPushButton[kelas="sekunder"]:hover { background-color: @{primerMuda}; }
QPushButton[kelas="bahaya"]       { background-color: @{bahaya}; }
QPushButton[kelas="bahaya"]:hover { background-color: @{bahayaGelap}; }

QLabel[kelas="terkunci"] { color: @{bahaya}; font-weight: 700; }
QLabel[kelas="terbuka"]  { color: @{sukses}; font-weight: 700; }

QGroupBox {
    background-color: @{permukaan}; border: 1px solid @{garis};
    border-radius: @{radius}; margin-top: 14px; padding: 12px; font-weight: 600;
}
QGroupBox::title {
    subcontrol-origin: margin; left: 12px; padding: 0 6px;
    color: @{primer}; background-color: @{latar};
}

QTabWidget::pane { border: 1px solid @{garis}; border-radius: @{radius}; top: -1px; }
QTabBar::tab {
    background-color: @{latar}; color: @{teksRedup}; padding: 9px 20px;
    border: 1px solid transparent; margin-right: 2px;
    border-top-left-radius: @{radius}; border-top-right-radius: @{radius};
}
QTabBar::tab:hover    { color: @{primer}; }
QTabBar::tab:selected {
    background-color: @{permukaan}; color: @{primer}; font-weight: 600;
    border: 1px solid @{garis}; border-bottom-color: @{permukaan};
}

QTableWidget {
    background-color: @{permukaan}; alternate-background-color: #f9fafb;
    border: 1px solid @{garis}; border-radius: @{radius};
    selection-background-color: @{primerMuda}; selection-color: @{teks};
}
QTableWidget::item { padding: 4px 6px; }
QHeaderView::section {
    background-color: @{primer}; color: white; padding: 7px 8px;
    border: none; font-weight: 600;
}

QScrollBar:vertical   { background: transparent; width: 10px; }
QScrollBar:horizontal { background: transparent; height: 10px; }
QScrollBar::handle:vertical, QScrollBar::handle:horizontal {
    background: @{garis}; border-radius: 5px; min-height: 24px; min-width: 24px;
}
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }

QStatusBar { background-color: @{permukaan}; border-top: 1px solid @{garis}; }
QToolTip   { background-color: @{teks}; color: white; border: none; padding: 4px 8px; }
)QSS";

    for (auto it = TEMA.cbegin(); it != TEMA.cend(); ++it)
        qss.replace("@{" + it.key() + "}", it.value());
    return qss;
}

// ---------- fungsi bantu kecil ----------
static QString q(const std::string &s)
{
    return QString::fromStdString(s);
}

static std::string s(const QString &t)
{
    return t.trimmed().toStdString();
}

// Beri "kelas" style ke widget (sekunder / bahaya / terkunci / terbuka)
static void kelas(QWidget *w, const char *nama)
{
    w->setProperty("kelas", nama);
    w->style()->unpolish(w);
    w->style()->polish(w);
}

static void aturLayout(QLayout *l)
{
    l->setContentsMargins(16, 16, 16, 16);
    l->setSpacing(10);
}

static void aturTabel(QTableWidget *t, const QStringList &header)
{
    t->setColumnCount(header.size());
    t->setHorizontalHeaderLabels(header);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setAlternatingRowColors(true);
    t->verticalHeader()->setVisible(false);
    t->verticalHeader()->setDefaultSectionSize(30);
    t->horizontalHeader()->setStretchLastSection(true);
    t->horizontalHeader()->setHighlightSections(false);
    t->setShowGrid(false);
    t->setFocusPolicy(Qt::NoFocus);
}

// ==========================================
// Konstruktor: menyusun semua tab
// ==========================================
MainWindow::MainWindow(bool dataDimuat, QWidget *parent)
    : QMainWindow(parent)
{
    qApp->setStyleSheet(buatStyleSheet());   // tema dipasang sekali di sini

    setWindowTitle("Sistem Aspirasi Mahasiswa");
    resize(900, 600);

    auto *tab = new QTabWidget;
    tab->addTab(buatTabFormulir(), "Formulir Aspirasi");
    tab->addTab(buatTabMasalah(), "Daftar Masalah");
    tab->addTab(buatTabPemilih(), "Daftar Pemilih");
    tab->addTab(buatTabLaporan(), "Laporan Rekap");
    tab->addTab(buatTabAdmin(), "Admin");
    setCentralWidget(tab);

    refreshSemua();

    if (dataDimuat)
        statusBar()->showMessage("Data sebelumnya berhasil dimuat dari file.", 5000);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    simpanData();   // pastikan semua data tersimpan sebelum keluar
    event->accept();
}

// ==========================================
// TAB 1: FORMULIR
// ==========================================
QWidget *MainWindow::buatTabFormulir()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    aturLayout(layout);
    auto *form = new QFormLayout;
    form->setSpacing(10);

    editNama = new QLineEdit;
    editNama->setPlaceholderText("Nama lengkap");

    editNim = new QLineEdit;
    editNim->setMaxLength(NIM_MAX);
    editNim->setPlaceholderText(QString::number(NIM_MIN) + " sampai " +
                                QString::number(NIM_MAX) + " digit angka");
    editNim->setValidator(new QRegularExpressionValidator(
        QRegularExpression("[0-9]*"), editNim));

    editFakultas = new QLineEdit;
    editJurusan = new QLineEdit;

    comboMasalah = new QComboBox;

    // Bagian "ajukan masalah baru" (hanya tampil jika dipilih)
    groupBaru = new QGroupBox("Masalah baru");
    auto *formBaru = new QFormLayout(groupBaru);
    comboKelompokBaru = new QComboBox;
    for (int k = 0; k < 3; k++)
        comboKelompokBaru->addItem(q(namaKelompok[k]), k + 1);
    editMasalahBaru = new QLineEdit;
    editMasalahBaru->setPlaceholderText("Tulis masalahnya");
    formBaru->addRow("Kelompok:", comboKelompokBaru);
    formBaru->addRow("Masalah:", editMasalahBaru);

    editKeterangan = new QPlainTextEdit;
    editKeterangan->setPlaceholderText("Alasan / penjelasan singkat (boleh dikosongkan)");
    editKeterangan->setMaximumHeight(90);

    form->addRow("Nama:", editNama);
    form->addRow("NIM:", editNim);
    form->addRow("Fakultas:", editFakultas);
    form->addRow("Jurusan:", editJurusan);
    form->addRow("Masalah dipilih:", comboMasalah);
    form->addRow(groupBaru);
    form->addRow("Keterangan:", editKeterangan);

    auto *btnKirim = new QPushButton("Kirim Aspirasi");
    auto *barisTombol = new QHBoxLayout;
    barisTombol->addStretch();
    barisTombol->addWidget(btnKirim);

    layout->addLayout(form);
    layout->addLayout(barisTombol);
    layout->addStretch();

    connect(btnKirim, &QPushButton::clicked, this, &MainWindow::onKirim);
    connect(comboMasalah, &QComboBox::currentIndexChanged,
            this, &MainWindow::onPilihanMasalahBerubah);
    return page;
}

// Mengisi ulang pilihan masalah (masalah yang sudah tuntas tidak ditampilkan)
void MainWindow::refreshComboMasalah()
{
    int sebelumnya = comboMasalah->currentData().toInt();

    comboMasalah->blockSignals(true);
    comboMasalah->clear();
    comboMasalah->addItem("-- Ajukan masalah baru --", 0);
    for (int i = 0; i < jumlahMasalah; i++) {
        if (statusMasalah[i] == 1) continue;
        QString teks = q(namaMasalah[i]) + " [" + q(namaKelompok[kelompokMasalah[i]]) +
                       "] | Suara: " + QString::number(hitungSuara(i));
        comboMasalah->addItem(teks, i + 1);   // data = nomor masalah (mulai dari 1)
    }
    int idx = comboMasalah->findData(sebelumnya);
    comboMasalah->setCurrentIndex(idx >= 0 ? idx : 0);
    comboMasalah->blockSignals(false);

    onPilihanMasalahBerubah();
}

void MainWindow::onPilihanMasalahBerubah()
{
    groupBaru->setVisible(comboMasalah->currentData().toInt() == 0);
}

void MainWindow::onKirim()
{
    std::string pesan;
    bool ok = kirimSuara(
        s(editNama->text()),
        s(editNim->text()),
        s(editFakultas->text()),
        s(editJurusan->text()),
        comboMasalah->currentData().toInt(),
        comboKelompokBaru->currentData().toInt(),
        s(editMasalahBaru->text()),
        s(editKeterangan->toPlainText()),
        pesan);

    if (!ok) {
        QMessageBox::warning(this, "Gagal", q(pesan));
        return;
    }

    QMessageBox::information(this, "Berhasil", q(pesan));
    editNama->clear();
    editNim->clear();
    editFakultas->clear();
    editJurusan->clear();
    editMasalahBaru->clear();
    editKeterangan->clear();
    refreshSemua();
}

// ==========================================
// TAB 2: DAFTAR MASALAH
// ==========================================
QWidget *MainWindow::buatTabMasalah()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    aturLayout(layout);

    comboFilter = new QComboBox;
    comboFilter->addItem("Semua", -1);
    for (int k = 0; k < 3; k++)
        comboFilter->addItem(q(namaKelompok[k]), k);

    auto *atas = new QHBoxLayout;
    atas->addWidget(new QLabel("Filter kelompok:"));
    atas->addWidget(comboFilter);
    atas->addStretch();

    tabelMasalah = new QTableWidget;
    aturTabel(tabelMasalah, {"No", "Masalah", "Kelompok", "Suara", "Status"});

    layout->addLayout(atas);
    layout->addWidget(tabelMasalah);

    connect(comboFilter, &QComboBox::currentIndexChanged, this,
            [this] { refreshTabelMasalah(); });
    return page;
}

void MainWindow::refreshTabelMasalah()
{
    int filter = comboFilter->currentData().toInt();

    tabelMasalah->setRowCount(0);
    for (int i = 0; i < jumlahMasalah; i++) {
        if (filter != -1 && kelompokMasalah[i] != filter) continue;

        int row = tabelMasalah->rowCount();
        tabelMasalah->insertRow(row);

        bool tuntas = (statusMasalah[i] == 1);
        QStringList kolom = {
            QString::number(i + 1),
            q(namaMasalah[i]),
            q(namaKelompok[kelompokMasalah[i]]),
            QString::number(hitungSuara(i)),
            tuntas ? "TUNTAS" : "Belum tuntas"
        };
        for (int c = 0; c < kolom.size(); c++) {
            auto *item = new QTableWidgetItem(kolom[c]);
            if (tuntas) item->setForeground(Qt::gray);
            tabelMasalah->setItem(row, c, item);
        }
    }
    tabelMasalah->resizeColumnsToContents();
}

// ==========================================
// TAB 3: DAFTAR PEMILIH (+ cari NIM / nama)
// ==========================================
QWidget *MainWindow::buatTabPemilih()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    aturLayout(layout);

    editCari = new QLineEdit;
    editCari->setPlaceholderText("Cari berdasarkan NIM atau nama...");
    editCari->setClearButtonEnabled(true);

    tabelPemilih = new QTableWidget;
    aturTabel(tabelPemilih,
              {"No", "Nama", "NIM", "Fakultas", "Jurusan", "Memilih", "Keterangan"});

    layout->addWidget(editCari);
    layout->addWidget(tabelPemilih);

    connect(editCari, &QLineEdit::textChanged, this, [this] { filterPemilih(); });
    return page;
}

void MainWindow::refreshTabelPemilih()
{
    tabelPemilih->setRowCount(0);
    for (int i = 0; i < jumlahPemilih; i++) {
        int row = tabelPemilih->rowCount();
        tabelPemilih->insertRow(row);

        QStringList kolom = {
            QString::number(i + 1),
            q(namaPemilih[i]),
            q(nimPemilih[i]),
            q(fakultasPemilih[i]),
            q(jurusanPemilih[i]),
            q(namaMasalah[masalahDipilih[i]]),
            q(keteranganPemilih[i])
        };
        for (int c = 0; c < kolom.size(); c++)
            tabelPemilih->setItem(row, c, new QTableWidgetItem(kolom[c]));
    }
    tabelPemilih->resizeColumnsToContents();
    filterPemilih();
}

void MainWindow::filterPemilih()
{
    QString kata = editCari->text().trimmed();
    for (int row = 0; row < tabelPemilih->rowCount(); row++) {
        bool cocok = kata.isEmpty()
        || tabelPemilih->item(row, 1)->text().contains(kata, Qt::CaseInsensitive)
            || tabelPemilih->item(row, 2)->text().contains(kata);
        tabelPemilih->setRowHidden(row, !cocok);
    }
}

// ==========================================
// TAB 4: LAPORAN REKAP
// ==========================================
QWidget *MainWindow::buatTabLaporan()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    aturLayout(layout);

    textLaporan = new QPlainTextEdit;
    textLaporan->setReadOnly(true);
    textLaporan->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

    layout->addWidget(textLaporan);
    return page;
}

void MainWindow::refreshLaporan()
{
    textLaporan->setPlainText(q(teksLaporan()));
}

// ==========================================
// TAB 5: ADMIN (dilindungi PIN)
// ==========================================
QWidget *MainWindow::buatTabAdmin()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    aturLayout(layout);

    // --- login ---
    auto *groupLogin = new QGroupBox("Login Admin");
    auto *barisLogin = new QHBoxLayout(groupLogin);
    editPin = new QLineEdit;
    editPin->setEchoMode(QLineEdit::Password);
    editPin->setPlaceholderText("Masukkan PIN Admin");
    auto *btnLogin = new QPushButton("Masuk");
    auto *btnKunci = new QPushButton("Kunci");
    kelas(btnKunci, "sekunder");
    labelAdmin = new QLabel("Terkunci");
    kelas(labelAdmin, "terkunci");
    barisLogin->addWidget(editPin);
    barisLogin->addWidget(btnLogin);
    barisLogin->addWidget(btnKunci);
    barisLogin->addWidget(labelAdmin);

    // --- panel admin (nonaktif sampai PIN benar) ---
    groupPanelAdmin = new QGroupBox("Pengelolaan Semester");
    groupPanelAdmin->setEnabled(false);
    auto *panel = new QVBoxLayout(groupPanelAdmin);

    comboSemester = new QComboBox;
    comboSemester->addItem("Semester 1", 1);
    comboSemester->addItem("Semester 2", 2);
    auto *btnProses = new QPushButton("Proses Top 3");
    auto *btnTutup = new QPushButton("Tutup Semester (tandai Top 3 tuntas)");
    kelas(btnTutup, "bahaya");   // aksi permanen = merah

    auto *barisAksi = new QHBoxLayout;
    barisAksi->addWidget(comboSemester);
    barisAksi->addWidget(btnProses);
    barisAksi->addWidget(btnTutup);
    barisAksi->addStretch();

    textHasilAdmin = new QPlainTextEdit;
    textHasilAdmin->setReadOnly(true);
    textHasilAdmin->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

    panel->addLayout(barisAksi);
    panel->addWidget(textHasilAdmin);

    layout->addWidget(groupLogin);
    layout->addWidget(groupPanelAdmin);

    connect(btnLogin, &QPushButton::clicked, this, &MainWindow::onLoginAdmin);
    connect(editPin, &QLineEdit::returnPressed, this, &MainWindow::onLoginAdmin);
    connect(btnKunci, &QPushButton::clicked, this, &MainWindow::onKunciAdmin);
    connect(btnProses, &QPushButton::clicked, this, &MainWindow::onProsesTop3);
    connect(btnTutup, &QPushButton::clicked, this, &MainWindow::onTutupSemester);
    return page;
}

void MainWindow::onLoginAdmin()
{
    if (!cekPin(editPin->text().toStdString())) {
        QMessageBox::warning(this, "Akses ditolak", "PIN salah!");
        editPin->clear();
        return;
    }
    editPin->clear();
    groupPanelAdmin->setEnabled(true);
    labelAdmin->setText("Terbuka");
    kelas(labelAdmin, "terbuka");
    refreshAdmin();
}

void MainWindow::onKunciAdmin()
{
    groupPanelAdmin->setEnabled(false);
    labelAdmin->setText("Terkunci");
    kelas(labelAdmin, "terkunci");
    editPin->clear();
}

void MainWindow::onProsesTop3()
{
    std::string pesan;
    int semester = comboSemester->currentData().toInt();
    if (!prosesTop3(semester, pesan)) {
        QMessageBox::warning(this, "Tidak bisa diproses", q(pesan));
        return;
    }
    refreshSemua();
}

void MainWindow::onTutupSemester()
{
    int semester = comboSemester->currentData().toInt();

    auto jawab = QMessageBox::question(
        this, "Tutup Semester",
        QString("Tutup Semester %1? Masalah Top 3 akan ditandai TUNTAS dan "
                "tidak bisa dibatalkan.").arg(semester));
    if (jawab != QMessageBox::Yes) return;

    std::string pesan;
    if (!tutupSemester(semester, pesan)) {
        QMessageBox::warning(this, "Tidak bisa ditutup", q(pesan));
        return;
    }
    QMessageBox::information(this, "Semester ditutup", q(pesan));
    refreshSemua();
}

void MainWindow::refreshAdmin()
{
    textHasilAdmin->setPlainText(q(teksTop3(1)) + "\n" + q(teksTop3(2)));
}

// ==========================================
// Menyegarkan semua tampilan setelah data berubah
// ==========================================
void MainWindow::refreshSemua()
{
    refreshComboMasalah();
    refreshTabelMasalah();
    refreshTabelPemilih();
    refreshLaporan();
    refreshAdmin();
}