package com.proyectospersonales.ventas.ui

import android.app.Application
import androidx.lifecycle.AndroidViewModel
import androidx.lifecycle.viewModelScope
import com.proyectospersonales.ventas.data.AppDatabase
import com.proyectospersonales.ventas.data.Sale
import kotlinx.coroutines.channels.Channel
import kotlinx.coroutines.flow.Flow
import kotlinx.coroutines.flow.SharingStarted
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.receiveAsFlow
import kotlinx.coroutines.flow.stateIn
import kotlinx.coroutines.launch

class SalesViewModel(application: Application) : AndroidViewModel(application) {
    private val dao = AppDatabase.get(application).saleDao()

    /** Todas las ventas, de la más reciente a la más antigua; `null` mientras carga. */
    val sales: StateFlow<List<Sale>?> = dao.observeAll()
        .stateIn(viewModelScope, SharingStarted.WhileSubscribed(5_000), null)

    // Canal con búfer: el mensaje no se pierde aunque la pantalla de inicio aún no esté visible.
    private val _messages = Channel<String>(Channel.BUFFERED)

    /** Mensajes breves para mostrar en un snackbar ("Venta guardada"). */
    val messages: Flow<String> = _messages.receiveAsFlow()

    fun save(sale: Sale) {
        viewModelScope.launch {
            dao.upsert(sale)
            _messages.send("Venta guardada")
        }
    }

    fun delete(id: Long) {
        viewModelScope.launch {
            dao.deleteById(id)
            _messages.send("Venta eliminada")
        }
    }
}
