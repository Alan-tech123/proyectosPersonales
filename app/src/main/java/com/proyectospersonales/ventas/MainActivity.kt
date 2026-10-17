package com.proyectospersonales.ventas

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.material3.CircularProgressIndicator
import androidx.compose.material3.Surface
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.remember
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.lifecycle.compose.collectAsStateWithLifecycle
import androidx.lifecycle.viewmodel.compose.viewModel
import androidx.navigation.NavType
import androidx.navigation.compose.NavHost
import androidx.navigation.compose.composable
import androidx.navigation.compose.rememberNavController
import androidx.navigation.navArgument
import com.proyectospersonales.ventas.ui.HomeScreen
import com.proyectospersonales.ventas.ui.SaleFormScreen
import com.proyectospersonales.ventas.ui.SalesViewModel
import com.proyectospersonales.ventas.ui.VentasTheme

private const val HOME_ROUTE = "home"
private const val SALE_ROUTE = "sale"
private const val SALE_ID_ARG = "id"
private const val NO_SALE_ID = -1L

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()
        setContent {
            VentasTheme {
                Surface(Modifier.fillMaxSize()) {
                    VentasApp()
                }
            }
        }
    }
}

@Composable
private fun VentasApp(viewModel: SalesViewModel = viewModel()) {
    val navController = rememberNavController()
    val sales by viewModel.sales.collectAsStateWithLifecycle()

    NavHost(navController = navController, startDestination = HOME_ROUTE) {
        composable(HOME_ROUTE) {
            HomeScreen(
                sales = sales,
                messages = viewModel.messages,
                onNewSale = { navController.navigate(SALE_ROUTE) },
                onOpenSale = { id -> navController.navigate("$SALE_ROUTE?$SALE_ID_ARG=$id") },
            )
        }
        composable(
            route = "$SALE_ROUTE?$SALE_ID_ARG={$SALE_ID_ARG}",
            arguments = listOf(
                navArgument(SALE_ID_ARG) {
                    type = NavType.LongType
                    defaultValue = NO_SALE_ID
                },
            ),
        ) { entry ->
            val saleId = entry.arguments?.getLong(SALE_ID_ARG) ?: NO_SALE_ID
            val list = sales
            if (list == null) {
                Box(Modifier.fillMaxSize(), contentAlignment = Alignment.Center) {
                    CircularProgressIndicator()
                }
            } else {
                // Se calcula una sola vez para que el formulario no cambie si la lista se actualiza.
                val existing = remember(saleId) { list.firstOrNull { it.id == saleId } }
                val suggestions = remember(list) { list.map { it.article }.distinct() }
                val deleteSale: () -> Unit = {
                    existing?.let { viewModel.delete(it.id) }
                    navController.popBackStack()
                }
                SaleFormScreen(
                    existing = existing,
                    articleSuggestions = suggestions,
                    onSave = { sale ->
                        viewModel.save(sale)
                        navController.popBackStack()
                    },
                    onDelete = if (existing != null) deleteSale else null,
                    onBack = { navController.popBackStack() },
                )
            }
        }
    }
}
