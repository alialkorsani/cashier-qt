.pragma library

function toCurrency(amount) {
    return (amount).toFixed(2).replace(/\d(?=(\d{3})+\.)/g,
                                       '$&,').replace(".00", "")
}
function dateTime(str) {
    return Qt.formatDateTime(Date.fromLocaleString(Qt.locale(), str,
                                                   "yyyy-MM-dd HH:mm"),
                             "dd.MM.yyyy | hh:mm ap")
}

function date(str) {
    return Qt.formatDateTime(Date.fromLocaleString(Qt.locale(), str,
                                                   "yyyy-MM-dd HH:mm"),
                             "dd.MM.yyyy")
}

function time(str) {
    return Qt.formatDateTime(Date.fromLocaleString(Qt.locale(), str,
                                                   "yyyy-MM-dd HH:mm"),
                             "hh:mm ap")
}
