package com.proyectospersonales.ventas.data

import androidx.room.Dao
import androidx.room.Query
import androidx.room.Upsert
import kotlinx.coroutines.flow.Flow

@Dao
interface SaleDao {
    @Query("SELECT * FROM sales ORDER BY createdAt DESC, id DESC")
    fun observeAll(): Flow<List<Sale>>

    /** Inserta la venta si `id == 0`, o actualiza la existente. */
    @Upsert
    suspend fun upsert(sale: Sale)

    @Query("DELETE FROM sales WHERE id = :id")
    suspend fun deleteById(id: Long)
}
