.pragma library

function status(model) {
    var result
    var now = Date.now()
    var fromDate = Date.fromLocaleString(Qt.locale(), model.fromDate,
                                         "yyyy-MM-dd")
    var toDate = Date.fromLocaleString(Qt.locale(), model.toDate, "yyyy-MM-dd")
    if (now >= fromDate && now <= toDate) {
        result = "active"
    } else if (now > toDate) {
        result = "expired"
    } else if (fromDate > now) {
        result = "pending"
    }
    return result
}
