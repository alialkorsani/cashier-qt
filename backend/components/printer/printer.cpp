#include "printer.h"
#include "receiptconfig.h"

Printer *Printer::instance = nullptr;

Printer::Printer(QObject *parent)
    : QObject{parent}
{
}
Printer::~Printer() {
    disconnectFromPrinter();
}

Printer *Printer::getInstance()
{
    if (instance==nullptr){
        qInfo()<<"new printer";
        instance = new Printer;
    }
    qInfo()<<"old printer";
    return instance;
}

Printer *Printer::printer_provider(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(engine)
    Q_UNUSED(scriptEngine)

    return Printer::getInstance();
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
    if (printer1->isOpen()) {
        printer1->disconnectFromHost();
        qDebug() << "Disconnected from printer";
    }
    if (printer2->isOpen()) {
        printer2->disconnectFromHost();
        qDebug() << "Disconnected from printer";
    }
}

void Printer::print(const int &id)
{



    if (!printer1->isOpen()) {
        printer1->connectToHost(QHostAddress(ReceiptConfig::printer1Address), ReceiptConfig::printerPort);
        if (printer1->waitForConnected(5000)) {
            qDebug() << "Connected to printer1:" << ReceiptConfig::printer1Address ;
        } else {
            qDebug() << "Error connecting to printer1:" << printer1->errorString();
        }
    }
    if (!printer2->isOpen()) {
        printer2->connectToHost(QHostAddress(ReceiptConfig::printer2Address), ReceiptConfig::printerPort);
        if (printer2->waitForConnected(5000)) {
            qDebug() << "Connected to printer2:" << ReceiptConfig::printer2Address ;
        } else {
            qDebug() << "Error connecting to printer2:" << printer2->errorString();
        }
    }

    QByteArray bill;
    QString itemsTable="<table class='table' width='100%' dir='rtl' border='1px'>";
    QSqlQuery itemsQuery;

    itemsQuery.prepare("SELECT order_items.*, categories.name AS category_name"
                       " FROM order_items"
                       " JOIN categories ON order_items.categoryId = categories.id"
                       " WHERE order_items.orderId =:orderId;");
    itemsQuery.bindValue(":orderId", id);

    if(itemsQuery.exec()){
        while(itemsQuery.next()){

            QString name =itemsQuery.value( 1 ).toString();
            QString count=itemsQuery.value( 4 ).toString();
            QString note=itemsQuery.value( 5 ).toString();
            QString price=itemsQuery.value( 6 ).toString();

            QString category=itemsQuery.value( 9 ).toString();

            note=note.length()>0?" "+ note:"";

            qDebug()<<note;
            itemsTable.append(

                        "  <tr>"
                        "    <td class='nowrap'>"+price+"</td>"
                                                        "<td >"+count+"</td>"
                                                                      "    <td width='100%'>"+category+" : "+name+note+"</td>"
                                                                                                                       "  </tr>"


                        );


        }


    }else {
        qInfo()<<"query error"<<itemsQuery.lastError().text();
    }
    itemsTable.append("</table>");


    QString orderTable="<table width='100%' dir='rtl' >";

    QSqlQuery orderQuery;
    orderQuery.prepare("SELECT * FROM orders WHERE id=:id");
    orderQuery.bindValue(":id",id);





    QString subTotalPrice;
    QString totalPrice;

    QString date;
    int orderNumber;
    QString discount;
    QString orderType;
    if(orderQuery.exec()){
        while(orderQuery.next()){
            totalPrice=orderQuery.value( 1 ).toString();
            subTotalPrice =orderQuery.value( 9 ).toString();
            date=orderQuery.value( 2 ).toString();
            orderNumber=orderQuery.value( 3 ).toInt();
            discount=orderQuery.value( 4 ).toString();
            orderType=orderQuery.value( 5 ).toString();
            //            float taxes=orderQuery.value( 6 ).toFloat();
            //            QString status=orderQuery.value( 7 ).toString();
            //            QString coupon=orderQuery.value( 8 ).toString();
            orderTable.append(
                        "<tr><td class='nowrap'>"+subTotalPrice+"</td><td width='100%'>السعر</td></tr>"
                        );
            orderTable.append(
                        "<tr><td class='nowrap'>"+discount+"</td><td width='100%'>الخصم</td></tr>"
                        );

            orderTable.append(
                        "<tr><td class='nowrap'>"+totalPrice+"</td><td width='100%'>السعر النهائي</td></tr>"
                        );

        }
    }else {
        qInfo()<<"query error"<<orderQuery.lastError().text();
    }


    orderTable.append("</table>");

    //*********************** print logo ************************//
    QImage logo(":/resources/images/logo-print.png");
    QImage monoLogo=logo.convertToFormat(QImage::Format_Mono);
    QByteArray bitLogo = convertImageToBitImage(monoLogo);
    int logoWidth = logo.width();
    int logoHeight = logo.height();
    int logoBytesPerLine = (logoWidth + 7) / 8;

    // Initialize the printer
    bill.append("\x1B\x40");
    bill.append("\x1B\x61\x31");


    // Set raster bit image mode
    QByteArray logoCmdRasterBitImageMode = QByteArray("\x1D\x76\x30\x00", 4);

    logoCmdRasterBitImageMode.append((char)(logoBytesPerLine % 256));
    logoCmdRasterBitImageMode.append((char)(logoBytesPerLine / 256));
    logoCmdRasterBitImageMode.append((char)(logoHeight % 256));
    logoCmdRasterBitImageMode.append((char)(logoHeight / 256));
    bill.append(logoCmdRasterBitImageMode);
    bill.append(bitLogo);
    bill.append("\x0A");


    //    QThread::msleep(0);
    //*********************** print items ************************//


    QString html = QString("<html>"
                           "<head>"
                           "<style>"

                           "table {"

                           "  border-collapse: collapse;"
                           "  width: 100%;"
                           "}"
                           //                           "h1 {"
                           //                           "  text-align: center;" // Add this line

                           //                           "}"
                           //                           "h2 {"
                           //                           "  text-align: center;" // Add this line

                           //                           "}"
                           "table td {"

                           "  padding:4px;"
                           "  text-align: left;"
                           "font-size:26px;"
                           "  word-wrap: break-word;"
                           "}"

                           ".table td {"
                           "  border: 1px solid white;"

                           "}"
                           ".center{"
                           "text-align:center;"
                           "}"
                           ".nowrap{"
                           " white-space: nowrap;"
                           "}"
                           "</style>"
                           "</head>"
                           "<body>"
                           "<h1 class='center'>"+ReceiptConfig::shopAddress+"</h1>"
                           "<h1 class='center'>( "+QString::number(orderNumber)+" ) "+orderType+"</h1>"
                                                                                                "<h2 class='center'>"+date +"</h2>"
                                                                                                                            "<h5></h5>"
                           +itemsTable+
                           orderTable+
                           "<h1 class='center'>"+ReceiptConfig::thankYou+"</h1>"
                           "<h1 class='center'>"+ReceiptConfig::followUs+"</h1>"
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
    monoImage.save(&buffer, "PNG");


    QByteArray bitImage = convertImageToBitImage(monoImage);
    int width = monoImage.width();
    int height = monoImage.height();
    int bytesPerLine = (width + 7) / 8;


    // Set raster bit image mode
    QByteArray cmdRasterBitImageMode = QByteArray("\x1D\x76\x30\x00", 4);

    cmdRasterBitImageMode.append((char)(bytesPerLine % 256));
    cmdRasterBitImageMode.append((char)(bytesPerLine / 256));
    cmdRasterBitImageMode.append((char)(height % 256));
    cmdRasterBitImageMode.append((char)(height / 256));

    bill.append(cmdRasterBitImageMode);
    bill.append(bitImage);



    bill.append("\x0A");



    //*********************** print qrcode ************************//
    QImage qrcode(":/resources/images/qr-code.png");
    QImage monoQrcode=qrcode.convertToFormat(QImage::Format_Mono);
    QByteArray bitQrcode = convertImageToBitImage(monoQrcode);
    int qrcodeWidth = qrcode.width();
    int qrcodeHeight = qrcode.height();
    int qrcodeBytesPerLine = (qrcodeWidth + 7) / 8;



    // Set raster bit image mode
    QByteArray qrcodeCmdRasterBitImageMode = QByteArray("\x1D\x76\x30\x00", 4);

    qrcodeCmdRasterBitImageMode.append((char)(qrcodeBytesPerLine % 256));
    qrcodeCmdRasterBitImageMode.append((char)(qrcodeBytesPerLine / 256));
    qrcodeCmdRasterBitImageMode.append((char)(qrcodeHeight % 256));
    qrcodeCmdRasterBitImageMode.append((char)(qrcodeHeight / 256));



    bill.append(qrcodeCmdRasterBitImageMode);
    bill.append(bitQrcode);

    bill.append("\x0A");


    bill.append("\x1D\x56\x41\x10");


    printer1->write(bill);

    QThread::msleep(0);


    printer2->write(bill);


}

void Printer::handleSocketError(QAbstractSocket::SocketError error)
{
    qDebug() << "Socket printer1 error:" << error << "-" << printer1->errorString();
    qDebug() << "Socket printer2 error:" << error << "-" << printer2->errorString();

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


