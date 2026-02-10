import { invoke } from '@tauri-apps/api/core';
import { get } from 'svelte/store';
import { isDemoMode, matrixStore, currentRoomId, rooms } from '../stores/matrix';
import type { Room } from '../types/matrix';

/**
 * Sync service for real-time Matrix updates
 * Handles periodic syncing with Matrix homeserver
 */

let syncInterval: number | null = null;
let isCurrentlySyncing = false;

// Sync every 5 seconds when active
const SYNC_INTERVAL_MS = 5000;

/**
 * Perform a single sync operation
 */
async function performSync(): Promise<void> {
  // Skip if in demo mode
  if (get(isDemoMode)) {
    return;
  }

  // Prevent overlapping syncs
  if (isCurrentlySyncing) {
    console.log('[Sync] Already syncing, skipping...');
    return;
  }

  try {
    isCurrentlySyncing = true;
    matrixStore.setSyncState({ is_syncing: true });

    // Call matrix_sync command
    await invoke('matrix_sync');

    // After sync, refresh rooms list to get updated state
    const updatedRooms = await invoke<Room[]>('matrix_get_rooms');
    matrixStore.setRooms(updatedRooms);

    // If we have a current room selected, refresh its messages
    const roomId = get(currentRoomId);
    if (roomId) {
      try {
        // Note: matrix_get_messages may return empty due to SDK limitations
        // but we call it anyway in case the SDK improves
        const messages = await invoke('matrix_get_messages', { roomId });
        if (messages && Array.isArray(messages) && messages.length > 0) {
          matrixStore.setMessagesForRoom(roomId, messages);
        }
      } catch (err) {
        console.warn('[Sync] Failed to get messages for room:', err);
      }
    }

    matrixStore.setSyncState({
      is_syncing: false,
      last_sync: Date.now(),
    });

    console.log('[Sync] Completed successfully');
  } catch (error) {
    console.error('[Sync] Failed:', error);
    matrixStore.setSyncState({ is_syncing: false });
  } finally {
    isCurrentlySyncing = false;
  }
}

/**
 * Start periodic sync polling
 */
export function startSync(): void {
  // Don't start if already running
  if (syncInterval !== null) {
    console.log('[Sync] Already running');
    return;
  }

  console.log('[Sync] Starting periodic sync...');

  // Perform initial sync immediately
  performSync();

  // Set up periodic sync
  syncInterval = window.setInterval(() => {
    performSync();
  }, SYNC_INTERVAL_MS);
}

/**
 * Stop periodic sync polling
 */
export function stopSync(): void {
  if (syncInterval !== null) {
    console.log('[Sync] Stopping periodic sync...');
    window.clearInterval(syncInterval);
    syncInterval = null;
    matrixStore.setSyncState({ is_syncing: false });
  }
}

/**
 * Manually trigger a sync (useful for pull-to-refresh, etc.)
 */
export async function manualSync(): Promise<void> {
  console.log('[Sync] Manual sync triggered');
  await performSync();
}
