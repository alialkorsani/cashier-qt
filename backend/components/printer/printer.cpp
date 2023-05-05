#include "printer.h"

Printer::Printer(QObject *parent)
    : QObject{parent}
{
    connectToPrinter("192.168.1.101",9100);
}
Printer::~Printer() {
    disconnectFromPrinter();
}

void Printer::print()
{
    qDebug()<<"print";
    const auto printers = QPrinterInfo::availablePrinters();

    for (const QPrinterInfo &printer : printers) {

        qDebug()<<"print"<<printer.printerName();
    }

    QPrinter printer(QPrinter::HighResolution);
    printer.setPrinterName("pos");

    // Set printer options, such as paper size and orientation
    QPageSize customPageSize(QSizeF(80, 200), QPageSize::Millimeter);
    QPageLayout pageLayout;
    pageLayout.setPageSize(customPageSize);
    pageLayout.setOrientation(QPageLayout::Portrait);
    pageLayout.setUnits(QPageLayout::Millimeter);
    pageLayout.setMargins(QMarginsF(5, 5, 5, 5));
    printer.setPageLayout(pageLayout);

    //    qDebug()<<"temp "<<temp;
    //    printer.setOutputFileName(temp+"/bill.pdf");
    //    printer.setPageSize(QPageSize::A4);
    //    printer.setFullPage(true);
    //    printer.setPageMargins(QMarginsF(0, 0, 0, 0));

    // Create a text document and set the text
    QTextDocument document;

    QString html = QString(
                "<html><head></head><body><center><img src=':/resources/images/placeholderImage.png' /> </center> <center> <p>%1</p> </center> <center> <div style='padding: 20px; border: 2px dotted gray; border-radius: 10px'>#%2</div> </center> <table cellpadding='0' cellspacing='0' width='100%'> <tr> <td style='color: gray; padding-top: 10px'>Order Type</td> <td style='text-align: right; padding-top: 10px'>Din in</td> </tr> <tr> <td style='color: gray; padding-top: 10px'>Order Number</td> <td style='text-align: right; padding-top: 10px'>10</td> </tr> <tr> <td colspan='2' style='padding-top: 10px'> <hr /> </td> </tr> <tr> <td style='color: gray; padding-top: 10px'>order1</td> <td style='text-align: right; padding-top: 10px'>10</td> </tr> <tr> <td style='color: gray; padding-top: 10px'>order1</td> <td style='text-align: right; padding-top: 10px'>10</td> </tr> <tr> <td colspan='2' style='padding-top: 10px'> <hr /> </td> </tr> <tr> <td style='color: gray; padding-top: 10px'>Items</td> <td style='text-align: right; padding-top: 10px'>3</td> </tr> <tr> <td style='color: gray; padding-top: 10px'>Discount</td> <td style='text-align: right; padding-top: 10px'>0</td> </tr> <tr> <td style='color: gray; padding-top: 10px'>Total</td> <td style='text-align: right; padding-top: 10px'>20</td> </tr> </table> </body></html>"
                );//.arg(order.date).arg(order.id);

    document.setHtml(html);

    // Print the document
    document.print(&printer);
}

void Printer::connectToPrinter(const QString &ipAddress, quint16 port)
{
    m_tcpSocket->connectToHost(QHostAddress(ipAddress), port);

    if (m_tcpSocket->waitForConnected(5000)) {
        qDebug() << "Connected to printer:" << ipAddress << ":" << port;
    } else {
        qDebug() << "Error connecting to printer:" << m_tcpSocket->errorString();
    }
}

void Printer::disconnectFromPrinter()
{
    if (m_tcpSocket->isOpen()) {
        m_tcpSocket->disconnectFromHost();
        qDebug() << "Disconnected from printer";
    }
}

void Printer::printText(const QString &text)
{
    if (!m_tcpSocket->isOpen()) {
        qDebug() << "Not connected to printer";
        return;
    }

    //print logo
        QImage logo("images/logo.png");
        QImage monoLogo=logo.convertToFormat(QImage::Format_Mono);
        QByteArray bitLogo = convertImageToBitImage(monoLogo);
        int logoWidth = logo.width();
        int logoHeight = logo.height();
        int logoBytesPerLine = (logoWidth + 7) / 8;

        // Initialize the printer
        m_tcpSocket->write("\x1B\x40");
        m_tcpSocket->write("\x1B\x61\x31");

        // Set raster bit image mode
        QByteArray logoCmdRasterBitImageMode = QByteArray("\x1D\x76\x30\x00", 4);

        logoCmdRasterBitImageMode.append((char)(logoBytesPerLine % 256));
        logoCmdRasterBitImageMode.append((char)(logoBytesPerLine / 256));
        logoCmdRasterBitImageMode.append((char)(logoHeight % 256));
        logoCmdRasterBitImageMode.append((char)(logoHeight / 256));

        m_tcpSocket->write(logoCmdRasterBitImageMode);
        m_tcpSocket->write(bitLogo);

        // Add a line feed
        m_tcpSocket->write("\x0A");
        QThread::msleep(0);


    QString html = QString("<html>"
                           "<head>"
                           "<style>"

                           "table {"
                       "  table-layout: fixed;" // Add this line
                           "  border-collapse: collapse;"
                           "  width: 100%;"
                           "}"
                           "h1 {"
                           "  text-align: center;" // Add this line

                           "}"
                           "th, td {"
                           "  border: 1px solid white;"
                           "  padding:4px;"
                           "  text-align: left;"
                           "font-size:30px;"
                           "  word-wrap: break-word;"

                           "}"

                           "</style>"
                           "</head>"
                           "<body>"
                           "<h1>عنوان المحل</h1>"
                          "<h1></h1>"
                           "<table dir='rtl' border='1px'>"

                           "  <tr>"
                           "    <td> Column 1</td>"
                           "    <td> Column 2</td>"
                           "    <td> Column 2</td>"
                           "  </tr>"
                           "  <tr>"
                           "    <td>Row Row Row Row Row Row Row 2, Column 1</td>"
                           "    <td>Column 2</td>"
                           "    <td>Column 2</td>"
                           "  </tr>"

                           "</table>"
                           "</body>"
                           "</html>");

    QTextDocument document;

    document.setHtml(html);

    int maxWidth =576;
    document.setTextWidth(maxWidth);

    QSize newSize = document.size().scaled(QSize(maxWidth, document.size().height()), Qt::KeepAspectRatio).toSize();
    QImage monoImage(newSize, QImage::Format_Mono);
    monoImage.fill(Qt::white);
    QPainter painter(&monoImage);
    document.drawContents(&painter);
    monoImage.invertPixels(QImage::InvertRgb);
    QByteArray imageData;
    QBuffer buffer(&imageData);
    buffer.open(QIODevice::WriteOnly);
    monoImage.save("dd.png", "PNG");

    //    monoImage.save(&buffer, "PNG");

    QByteArray bitImage = convertImageToBitImage(monoImage);
    int width = monoImage.width();
    int height = monoImage.height();
    int bytesPerLine = (width + 7) / 8;

    // Initialize the printer
    m_tcpSocket->write("\x1B\x40");

    // Set raster bit image mode
    QByteArray cmdRasterBitImageMode = QByteArray("\x1D\x76\x30\x00", 4);

    cmdRasterBitImageMode.append((char)(bytesPerLine % 256));
    cmdRasterBitImageMode.append((char)(bytesPerLine / 256));
    cmdRasterBitImageMode.append((char)(height % 256));
    cmdRasterBitImageMode.append((char)(height / 256));

    m_tcpSocket->write(cmdRasterBitImageMode);
    m_tcpSocket->write(bitImage);

    // Add a line feed
    m_tcpSocket->write("\x0A");
    QThread::msleep(0);
    // Cut the paper
    m_tcpSocket->write("\x1D\x56\x41\x10");

    //    m_tcpSocket->write("\x1D\x56\x41");

    // commands.append("\x1D\x56\x42\x00");


    // Write the ESC/POS command to the printer

    //   escPosCommands.append("\x1D\x56\x41"); // Full cut
    //   escPosCommands.append("\x1B\x40");
    //    m_tcpSocket->write(escPosCommands);



}

void Printer::handleSocketError(QAbstractSocket::SocketError error)
{
    qDebug() << "Socket error:" << error << "-" << m_tcpSocket->errorString();

}

QByteArray Printer::convertImageToBitImage(QImage image)
{
    int width = image.width();
    int height = image.height();
    int bytesPerLine = (width + 7) / 8;
    QByteArray bitImage(bytesPerLine * height, 0);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            bool pixel = image.pixelColor(x, y).black() > 0;
            if (pixel) {
                bitImage[y * bytesPerLine + x / 8] |= (0x80 >> (x % 8));
            }
        }
    }
    return bitImage;
}


