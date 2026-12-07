
}

// determina el tipo de cliente segun el total de unidades que lleva
string identificarTipoPorUnidades(int totalUnidades) {
    if (totalUnidades >= 13) return "Empresa";
    if (totalUnidades >= 6) return "Mayorista";