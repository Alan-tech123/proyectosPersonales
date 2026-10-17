package com.proyectospersonales.ventas.data

import androidx.room.Entity
import androidx.room.PrimaryKey

/**
 * Una venta registrada. El costo se guarda por pieza y en centavos para evitar
 * errores de redondeo; el total siempre se calcula como piezas × costo.
 */
@Entity(tableName = "sales")
data class Sale(
    @PrimaryKey(autoGenerate = true) val id: Long = 0,
    val article: String,
    val pieces: Int,
    val unitCostCents: Long,
    val paymentMethod: PaymentMethod,
    val comments: String = "",
    val createdAt: Long,
) {
    val totalCents: Long get() = pieces * unitCostCents
}
