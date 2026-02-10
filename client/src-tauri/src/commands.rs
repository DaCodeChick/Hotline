use tauri::State;
use tracing::{info, error};
use serde::{Serialize, Deserialize};
use crate::state::AppState;
use crate::matrix;

#[tauri::command]
pub fn greet(name: &str) -> String {
    format!("Hello, {}! Welcome to Hotline Connect 2.0", name)
}

#[derive(Serialize, Deserialize, Debug)]
pub struct RoomData {
    pub id: String,
    pub name: String,
    pub topic: Option<String>,
    pub avatar_url: Option<String>,
    pub unread_count: u64,
    pub is_direct: bool,
    pub member_count: u64,
}

#[derive(Serialize, Deserialize, Debug)]
pub struct MessageData {
    pub id: String,
    pub room_id: String,
    pub sender: String,
    pub sender_display_name: Option<String>,
    pub sender_avatar_url: Option<String>,
    pub content: String,
    pub timestamp: i64,
    pub event_type: String,
    pub is_edited: bool,
}

#[derive(Serialize, Deserialize, Debug)]
pub struct RoomMemberData {
    pub user_id: String,
    pub display_name: Option<String>,
    pub avatar_url: Option<String>,
    pub membership: String,
    pub power_level: i64,
}

#[derive(Serialize, Deserialize, Debug)]
pub struct LoginResponse {
    pub user_id: String,
    pub access_token: String,
    pub homeserver: String,
    pub device_id: String,
}

#[tauri::command]
pub async fn matrix_login(
    homeserver: String,
    username: String,
    password: String,
    state: State<'_, AppState>,
) -> Result<LoginResponse, String> {
    info!("Login command called for user: {}", username);
    
    // Create Matrix client
    let client = matrix::create_client(&homeserver)
        .await
        .map_err(|e| {
            error!("Failed to create Matrix client: {}", e);
            format!("Failed to connect to homeserver: {}", e)
        })?;
    
    // Login
    let response = matrix::login(&client, &username, &password)
        .await
        .map_err(|e| {
            error!("Failed to login: {}", e);
            format!("Login failed: {}", e)
        })?;
    
    // Store client in app state
    let mut matrix_client = state.matrix_client.lock().await;
    *matrix_client = Some(client);
    
    info!("Successfully logged in as {}", response.user_id);
    Ok(response)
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

#[tauri::command]
pub async fn matrix_get_rooms(
    state: State<'_, AppState>,
) -> Result<Vec<RoomData>, String> {
    info!("Get rooms command called");
    
    let matrix_client = state.matrix_client.lock().await;
    
    if let Some(client) = matrix_client.as_ref() {
        let rooms = matrix::get_rooms(client)
            .await
            .map_err(|e| {
                error!("Failed to get rooms: {}", e);
                format!("Failed to get rooms: {}", e)
            })?;
        
        Ok(rooms)
    } else {
        Err("Not logged in".to_string())
    }
}

#[tauri::command]
pub async fn matrix_get_messages(
    room_id: String,
    limit: Option<u64>,
    state: State<'_, AppState>,
) -> Result<Vec<MessageData>, String> {
    info!("Get messages command called for room: {}", room_id);
    
    let matrix_client = state.matrix_client.lock().await;
    
    if let Some(client) = matrix_client.as_ref() {
        let messages = matrix::get_messages(client, &room_id, limit.unwrap_or(50))
            .await
            .map_err(|e| {
                error!("Failed to get messages: {}", e);
                format!("Failed to get messages: {}", e)
            })?;
        
        Ok(messages)
    } else {
        Err("Not logged in".to_string())
    }
}

#[tauri::command]
pub async fn matrix_send_message(
    room_id: String,
    message: String,
    state: State<'_, AppState>,
) -> Result<String, String> {
    info!("Send message command called for room: {}", room_id);
    
    let matrix_client = state.matrix_client.lock().await;
    
    if let Some(client) = matrix_client.as_ref() {
        let event_id = matrix::send_message(client, &room_id, &message)
            .await
            .map_err(|e| {
                error!("Failed to send message: {}", e);
                format!("Failed to send message: {}", e)
            })?;
        
        Ok(event_id)
    } else {
        Err("Not logged in".to_string())
    }
}

#[tauri::command]
pub async fn matrix_get_room_members(
    room_id: String,
    state: State<'_, AppState>,
) -> Result<Vec<RoomMemberData>, String> {
    info!("Get room members command called for room: {}", room_id);
    
    let matrix_client = state.matrix_client.lock().await;
    
    if let Some(client) = matrix_client.as_ref() {
        let members = matrix::get_room_members(client, &room_id)
            .await
            .map_err(|e| {
                error!("Failed to get room members: {}", e);
                format!("Failed to get room members: {}", e)
            })?;
        
        Ok(members)
    } else {
        Err("Not logged in".to_string())
    }
}

#[tauri::command]
pub async fn matrix_create_room(
    name: String,
    topic: Option<String>,
    is_direct: bool,
    state: State<'_, AppState>,
) -> Result<String, String> {
    info!("Create room command called: {}", name);
    
    let matrix_client = state.matrix_client.lock().await;
    
    if let Some(client) = matrix_client.as_ref() {
        let room_id = matrix::create_room(client, &name, topic.as_deref(), is_direct)
            .await
            .map_err(|e| {
                error!("Failed to create room: {}", e);
                format!("Failed to create room: {}", e)
            })?;
        
        Ok(room_id)
    } else {
        Err("Not logged in".to_string())
    }
}

#[tauri::command]
pub async fn matrix_join_room(
    room_id_or_alias: String,
    state: State<'_, AppState>,
) -> Result<String, String> {
    info!("Join room command called: {}", room_id_or_alias);
    
    let matrix_client = state.matrix_client.lock().await;
    
    if let Some(client) = matrix_client.as_ref() {
        let room_id = matrix::join_room(client, &room_id_or_alias)
            .await
            .map_err(|e| {
                error!("Failed to join room: {}", e);
                format!("Failed to join room: {}", e)
            })?;
        
        Ok(room_id)
    } else {
        Err("Not logged in".to_string())
    }
}
