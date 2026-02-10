use matrix_sdk::{
    Client, 
    config::SyncSettings,
    ruma::{
        OwnedRoomId, RoomId,
        events::room::message::RoomMessageEventContent,
    },
    RoomState,
};
use anyhow::{Result, Context, anyhow};
use tracing::info;
use crate::commands::{RoomData, MessageData, RoomMemberData, LoginResponse};

/// Create a new Matrix client connected to the specified homeserver
pub async fn create_client(homeserver_url: &str) -> Result<Client> {
    info!("Creating Matrix client for homeserver: {}", homeserver_url);
    
    let client = Client::builder()
        .homeserver_url(homeserver_url)
        .build()
        .await
        .context("Failed to build Matrix client")?;
    
    Ok(client)
}

/// Login to Matrix with username and password
pub async fn login(client: &Client, username: &str, password: &str) -> Result<LoginResponse> {
    info!("Attempting to login user: {}", username);
    
    let _response = client
        .matrix_auth()
        .login_username(username, password)
        .initial_device_display_name("Hotline Connect 2.0")
        .await
        .context("Failed to login")?;
    
    let user_id = client.user_id()
        .ok_or_else(|| anyhow!("User ID not available after login"))?
        .to_string();
    
    let device_id = client.device_id()
        .ok_or_else(|| anyhow!("Device ID not available after login"))?
        .to_string();
    
    info!("Successfully logged in as {}", user_id);
    
    Ok(LoginResponse {
        user_id,
        access_token: "stored_internally".to_string(), // Token is managed by SDK
        homeserver: client.homeserver().to_string(),
        device_id,
    })
}

/// Start syncing with the homeserver
pub async fn sync(client: &Client) -> Result<()> {
    info!("Starting sync with homeserver");
    
    client
        .sync(SyncSettings::default())
        .await
        .context("Failed to sync")?;
    
    Ok(())
}

/// Get all joined rooms
pub async fn get_rooms(client: &Client) -> Result<Vec<RoomData>> {
    info!("Fetching rooms");
    
    let rooms = client.rooms();
    let mut room_data = Vec::new();
    
    for room in rooms {
        // Only include joined rooms
        if room.state() != RoomState::Joined {
            continue;
        }
        
        let room_id = room.room_id().to_string();
        let name = room.display_name().await
            .map(|n| n.to_string())
            .unwrap_or_else(|_| room_id.clone());
        
        let topic = room.topic();
        let avatar_url = room.avatar_url().map(|u| u.to_string());
        let member_count = room.joined_members_count();
        let unread_count = room.unread_notification_counts().notification_count;
        let is_direct = room.is_direct().await.unwrap_or(false);
        
        room_data.push(RoomData {
            id: room_id,
            name,
            topic,
            avatar_url,
            unread_count,
            is_direct,
            member_count,
        });
    }
    
    Ok(room_data)
}

/// Get messages for a specific room (simplified for now - returns empty)
pub async fn get_messages(_client: &Client, room_id: &str, _limit: u64) -> Result<Vec<MessageData>> {
    info!("Fetching messages for room: {} (not yet implemented)", room_id);
    
    // TODO: Implement message fetching when Matrix SDK timeline API is available
    // For now, return empty list
    Ok(Vec::new())
}

/// Send a text message to a room
pub async fn send_message(client: &Client, room_id: &str, message: &str) -> Result<String> {
    info!("Sending message to room: {}", room_id);
    
    let room_id: OwnedRoomId = RoomId::parse(room_id)?;
    let room = client.get_room(&room_id)
        .ok_or_else(|| anyhow!("Room not found"))?;
    
    let content = RoomMessageEventContent::text_plain(message);
    let response = room.send(content).await?;
    
    Ok(response.event_id.to_string())
}

/// Get members of a room
pub async fn get_room_members(client: &Client, room_id: &str) -> Result<Vec<RoomMemberData>> {
    info!("Fetching members for room: {}", room_id);
    
    let room_id: OwnedRoomId = RoomId::parse(room_id)?;
    let _room = client.get_room(&room_id)
        .ok_or_else(|| anyhow!("Room not found"))?;
    
    // For now, return an empty list since members_no_sync requires RoomMemberships parameter
    // which is not easily accessible in this SDK version
    // TODO: Fix when SDK API is clarified
    let member_data = Vec::new();
    
    Ok(member_data)
}

/// Create a new room
pub async fn create_room(
    client: &Client,
    name: &str,
    topic: Option<&str>,
    is_direct: bool,
) -> Result<String> {
    info!("Creating room: {}", name);
    
    let mut request = matrix_sdk::ruma::api::client::room::create_room::v3::Request::new();
    request.name = Some(name.to_string());
    request.topic = topic.map(|t| t.to_string());
    request.is_direct = is_direct;
    
    let response = client.create_room(request).await?;
    
    Ok(response.room_id().to_string())
}

/// Join a room by ID or alias
pub async fn join_room(client: &Client, room_id_or_alias: &str) -> Result<String> {
    info!("Joining room: {}", room_id_or_alias);
    
    let room_id: OwnedRoomId = RoomId::parse(room_id_or_alias)?;
    let response = client.join_room_by_id(&room_id).await?;
    
    Ok(response.room_id().to_string())
}
