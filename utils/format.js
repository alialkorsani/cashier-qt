.pragma library

function toCurrency(amount) {
    return (amount).toFixed(2).replace(/\d(?=(\d{3})+\.)/g,
                                       '$&,').replace(".00", "")
}
