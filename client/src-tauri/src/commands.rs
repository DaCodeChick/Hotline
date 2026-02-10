use tauri::State;
use tracing::{info, error};
use crate::state::AppState;
use crate::matrix;

#[tauri::command]
pub fn greet(name: &str) -> String {
    format!("Hello, {}! Welcome to Hotline Connect 2.0", name)
}

#[tauri::command]
pub async fn matrix_login(
    homeserver: String,
    username: String,
    password: String,
    state: State<'_, AppState>,
) -> Result<String, String> {
    info!("Login command called for user: {}", username);
    
    // Create Matrix client
    let client = matrix::create_client(&homeserver)
        .await
        .map_err(|e| {
            error!("Failed to create Matrix client: {}", e);
            format!("Failed to connect to homeserver: {}", e)
        })?;
    
    // Login
    matrix::login(&client, &username, &password)
        .await
        .map_err(|e| {
            error!("Failed to login: {}", e);
            format!("Login failed: {}", e)
        })?;
    
    // Store client in app state
    let mut matrix_client = state.matrix_client.lock().await;
    *matrix_client = Some(client);
    
    Ok(format!("Successfully logged in as {}", username))
}

#[tauri::command]
pub async fn matrix_sync(
    state: State<'_, AppState>,
) -> Result<String, String> {
    info!("Sync command called");
    
    let matrix_client = state.matrix_client.lock().await;
    
    if let Some(client) = matrix_client.as_ref() {
        matrix::sync(client)
            .await
            .map_err(|e| {
                error!("Failed to sync: {}", e);
                format!("Sync failed: {}", e)
            })?;
        
        Ok("Sync completed".to_string())
    } else {
        Err("Not logged in".to_string())
    }
}
