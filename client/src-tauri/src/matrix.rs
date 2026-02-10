use matrix_sdk::{Client, config::SyncSettings};
use anyhow::{Result, Context};
use tracing::{info, error};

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
pub async fn login(client: &Client, username: &str, password: &str) -> Result<()> {
    info!("Attempting to login user: {}", username);
    
    client
        .matrix_auth()
        .login_username(username, password)
        .initial_device_display_name("Hotline Connect 2.0")
        .await
        .context("Failed to login")?;
    
    info!("Successfully logged in as {}", username);
    Ok(())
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
