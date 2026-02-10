use matrix_sdk::Client;
use std::sync::Arc;
use tokio::sync::Mutex;

/// Application state that persists across the lifetime of the app
pub struct AppState {
    pub matrix_client: Arc<Mutex<Option<Client>>>,
}

impl AppState {
    pub fn new() -> Self {
        Self {
            matrix_client: Arc::new(Mutex::new(None)),
        }
    }
}

impl Default for AppState {
    fn default() -> Self {
        Self::new()
    }
}
