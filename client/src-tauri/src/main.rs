// Prevents additional console window on Windows in release builds
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use tracing::info;
use tracing_subscriber;

mod matrix;
mod commands;
mod state;

use state::AppState;

fn main() {
    // Initialize logging
    tracing_subscriber::fmt()
        .with_env_filter(
            tracing_subscriber::EnvFilter::from_default_env()
                .add_directive(tracing::Level::INFO.into()),
        )
        .init();

    info!("Starting Hotline Connect 2.0");

    tauri::Builder::default()
        .plugin(tauri_plugin_shell::init())
        .manage(AppState::new())
        .invoke_handler(tauri::generate_handler![
            commands::greet,
            commands::matrix_login,
            commands::matrix_sync,
            commands::matrix_get_rooms,
            commands::matrix_get_messages,
            commands::matrix_send_message,
            commands::matrix_get_room_members,
            commands::matrix_create_room,
            commands::matrix_join_room,
        ])
        .run(tauri::generate_context!())
        .expect("error while running tauri application");
}
