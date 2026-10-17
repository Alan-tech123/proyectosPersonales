package com.proyectospersonales.ventas.ui

import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.PaddingValues
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.Add
import androidx.compose.material.icons.filled.Share
import androidx.compose.material3.Card
import androidx.compose.material3.CardDefaults
import androidx.compose.material3.CircularProgressIndicator
import androidx.compose.material3.ExperimentalMaterial3Api
import androidx.compose.material3.ExtendedFloatingActionButton
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Scaffold
import androidx.compose.material3.SnackbarHost
import androidx.compose.material3.SnackbarHostState
import androidx.compose.material3.Text
import androidx.compose.material3.TopAppBar
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.remember
import androidx.compose.runtime.rememberCoroutineScope
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import com.proyectospersonales.ventas.data.PaymentMethod
import com.proyectospersonales.ventas.data.Sale
import com.proyectospersonales.ventas.export.CsvShare
import com.proyectospersonales.ventas.util.DaySummary
import com.proyectospersonales.ventas.util.Money
import com.proyectospersonales.ventas.util.dayLabel
import com.proyectospersonales.ventas.util.groupByDay
import com.proyectospersonales.ventas.util.piezasLabel
import com.proyectospersonales.ventas.util.summarizeDay
import com.proyectospersonales.ventas.util.timeLabel
import com.proyectospersonales.ventas.util.ventasLabel
import java.time.LocalDate
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.flow.Flow
import kotlinx.coroutines.launch
import kotlinx.coroutines.withContext

@OptIn(ExperimentalMaterial3Api::class)
@Composable
fun HomeScreen(
    sales: List<Sale>?,
    messages: Flow<String>,
    onNewSale: () -> Unit,
    onOpenSale: (Long) -> Unit,
) {
    val snackbarHostState = remember { SnackbarHostState() }
    val context = LocalContext.current
    val scope = rememberCoroutineScope()

    LaunchedEffect(messages) {
        messages.collect { snackbarHostState.showSnackbar(it) }
    }

    Scaffold(
        topBar = {
            TopAppBar(
                title = { Text("Ventas", fontWeight = FontWeight.Bold) },
                actions = {
                    IconButton(
                        onClick = {
                            val list = sales.orEmpty()
                            scope.launch {
                                if (list.isEmpty()) {
                                    snackbarHostState.showSnackbar("Aún no hay ventas para exportar")
                                } else {
                                    val intent = withContext(Dispatchers.IO) {
                                        CsvShare.createShareIntent(context, list)
                                    }
                                    context.startActivity(intent)
                                }
                            }
                        },
                    ) {
                        Icon(Icons.Default.Share, contentDescription = "Exportar ventas a CSV")
                    }
                },
            )
        },
        floatingActionButton = {
            ExtendedFloatingActionButton(
                text = { Text("Nueva venta", style = MaterialTheme.typography.titleMedium) },
                icon = { Icon(Icons.Default.Add, contentDescription = null) },
                onClick = onNewSale,
            )
        },
        snackbarHost = { SnackbarHost(snackbarHostState) },
    ) { padding ->
        when {
            sales == null -> Box(Modifier.padding(padding).fillMaxSize(), contentAlignment = Alignment.Center) {
                CircularProgressIndicator()
            }

            sales.isEmpty() -> EmptyState(Modifier.padding(padding))

            else -> SalesList(sales, onOpenSale, Modifier.padding(padding))
        }
    }
}

@Composable
private fun SalesList(sales: List<Sale>, onOpenSale: (Long) -> Unit, modifier: Modifier = Modifier) {
    val today = remember(sales) { LocalDate.now() }
    val summary = remember(sales) { summarizeDay(sales, today) }
    val groups = remember(sales) { groupByDay(sales) }

    LazyColumn(
        modifier = modifier.fillMaxSize(),
        // El espacio inferior evita que el botón "Nueva venta" tape la última venta.
        contentPadding = PaddingValues(start = 16.dp, end = 16.dp, top = 8.dp, bottom = 96.dp),
        verticalArrangement = Arrangement.spacedBy(8.dp),
    ) {
        item(key = "today") { TodayCard(summary) }
        groups.forEach { group ->
            item(key = "day-${group.date}") {
                Text(
                    text = dayLabel(group.date, today),
                    style = MaterialTheme.typography.titleSmall,
                    color = MaterialTheme.colorScheme.primary,
                    modifier = Modifier.padding(top = 12.dp),
                )
            }
            items(group.sales, key = { it.id }) { sale ->
                SaleRow(sale, onClick = { onOpenSale(sale.id) })
            }
        }
    }
}

@Composable
private fun TodayCard(summary: DaySummary) {
    Card(
        modifier = Modifier.fillMaxWidth(),
        colors = CardDefaults.cardColors(
            containerColor = MaterialTheme.colorScheme.primaryContainer,
            contentColor = MaterialTheme.colorScheme.onPrimaryContainer,
        ),
    ) {
        Column(Modifier.padding(20.dp)) {
            Text("Hoy", style = MaterialTheme.typography.titleMedium)
            Text(
                text = Money.format(summary.totalCents),
                style = MaterialTheme.typography.displaySmall,
                fontWeight = FontWeight.Bold,
            )
            Text(ventasLabel(summary.count), style = MaterialTheme.typography.bodyMedium)
            Spacer(Modifier.height(12.dp))
            HorizontalDivider(color = MaterialTheme.colorScheme.onPrimaryContainer.copy(alpha = 0.2f))
            Spacer(Modifier.height(12.dp))
            Row(Modifier.fillMaxWidth()) {
                PaymentMethod.entries.forEach { method ->
                    Column(Modifier.weight(1f), horizontalAlignment = Alignment.CenterHorizontally) {
                        Text(method.label, style = MaterialTheme.typography.labelMedium)
                        Text(
                            text = Money.format(summary.byMethod[method] ?: 0L),
                            style = MaterialTheme.typography.titleSmall,
                            fontWeight = FontWeight.SemiBold,
                        )
                    }
                }
            }
        }
    }
}

@OptIn(ExperimentalMaterial3Api::class)
@Composable
private fun SaleRow(sale: Sale, onClick: () -> Unit) {
    Card(onClick = onClick, modifier = Modifier.fillMaxWidth()) {
        Row(
            modifier = Modifier.padding(16.dp),
            verticalAlignment = Alignment.CenterVertically,
        ) {
            Column(Modifier.weight(1f)) {
                Text(
                    text = sale.article,
                    style = MaterialTheme.typography.titleMedium,
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis,
                )
                Text(
                    text = "${piezasLabel(sale.pieces)} × ${Money.format(sale.unitCostCents)}",
                    style = MaterialTheme.typography.bodyMedium,
                    color = MaterialTheme.colorScheme.onSurfaceVariant,
                )
                if (sale.comments.isNotBlank()) {
                    Text(
                        text = sale.comments,
                        style = MaterialTheme.typography.bodySmall,
                        color = MaterialTheme.colorScheme.onSurfaceVariant,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis,
                    )
                }
            }
            Column(horizontalAlignment = Alignment.End, modifier = Modifier.padding(start = 12.dp)) {
                Text(
                    text = Money.format(sale.totalCents),
                    style = MaterialTheme.typography.titleLarge,
                    fontWeight = FontWeight.Bold,
                )
                Text(
                    text = sale.paymentMethod.label,
                    style = MaterialTheme.typography.labelMedium,
                    color = MaterialTheme.colorScheme.primary,
                )
                Text(
                    text = sale.timeLabel(),
                    style = MaterialTheme.typography.labelSmall,
                    color = MaterialTheme.colorScheme.onSurfaceVariant,
                )
            }
        }
    }
}

@Composable
private fun EmptyState(modifier: Modifier = Modifier) {
    Box(modifier.fillMaxSize().padding(32.dp), contentAlignment = Alignment.Center) {
        Column(horizontalAlignment = Alignment.CenterHorizontally) {
            Text("Aún no hay ventas", style = MaterialTheme.typography.titleLarge, textAlign = TextAlign.Center)
            Spacer(Modifier.height(8.dp))
            Text(
                text = "Toca «Nueva venta» para registrar la primera.",
                style = MaterialTheme.typography.bodyLarge,
                color = MaterialTheme.colorScheme.onSurfaceVariant,
                textAlign = TextAlign.Center,
            )
        }
    }
}
