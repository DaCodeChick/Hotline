import { writable, derived, get } from 'svelte/store';
import type { Room, Message, RoomMember, LoginSession, SyncState } from '../types/matrix';

// Demo mode flag
export const isDemoMode = writable(false);

// Authentication state
export const session = writable<LoginSession | null>(null);
export const isLoggedIn = derived(
  [session, isDemoMode],
  ([$session, $isDemoMode]) => $session !== null || $isDemoMode
);

// Rooms state
export const rooms = writable<Room[]>([]);
export const currentRoomId = writable<string | null>(null);

// Current room derived store
export const currentRoom = derived(
  [rooms, currentRoomId],
  ([$rooms, $currentRoomId]) => {
    if (!$currentRoomId) return null;
    return $rooms.find(room => room.id === $currentRoomId) || null;
  }
);

// Messages state (keyed by room_id)
export const messagesByRoom = writable<Record<string, Message[]>>({});

// Current room messages
export const currentRoomMessages = derived(
  [messagesByRoom, currentRoomId],
  ([$messagesByRoom, $currentRoomId]) => {
    if (!$currentRoomId) return [];
    return $messagesByRoom[$currentRoomId] || [];
  }
);

// Room members state (keyed by room_id)
export const membersByRoom = writable<Record<string, RoomMember[]>>({});

// Current room members
export const currentRoomMembers = derived(
  [membersByRoom, currentRoomId],
  ([$membersByRoom, $currentRoomId]) => {
    if (!$currentRoomId) return [];
    return $membersByRoom[$currentRoomId] || [];
  }
);

// Sync state
export const syncState = writable<SyncState>({
  is_syncing: false,
  last_sync: null,
});

// Store actions
export const matrixStore = {
  // Enable demo mode
  enableDemoMode() {
    isDemoMode.set(true);
  },

  // Disable demo mode
  disableDemoMode() {
    isDemoMode.set(false);
  },

  // Set login session (for real Matrix login)
  setSession(sessionData: LoginSession) {
    session.set(sessionData);
    isDemoMode.set(false); // Disable demo mode when logging in for real
  },

  // Set demo session (for demo mode)
  setDemoSession(sessionData: LoginSession) {
    session.set(sessionData);
    // Note: isDemoMode should already be true, we don't change it here
  },

  // Clear session (logout)
  clearSession() {
    session.set(null);
    rooms.set([]);
    messagesByRoom.set({});
    membersByRoom.set({});
    currentRoomId.set(null);
  },

  // Update rooms list
  setRooms(roomList: Room[]) {
    rooms.set(roomList);
  },

  // Add or update a single room
  updateRoom(room: Room) {
    rooms.update($rooms => {
      const index = $rooms.findIndex(r => r.id === room.id);
      if (index >= 0) {
        $rooms[index] = room;
      } else {
        $rooms.push(room);
      }
      return $rooms;
    });
  },

  // Set current room
  selectRoom(roomId: string) {
    currentRoomId.set(roomId);
  },

  // Add messages to a room
  setMessagesForRoom(roomId: string, messages: Message[]) {
    messagesByRoom.update($messages => {
      $messages[roomId] = messages;
      return $messages;
    });
  },

  // Add a single message to a room
  addMessage(roomId: string, message: Message) {
    messagesByRoom.update($messages => {
      if (!$messages[roomId]) {
        $messages[roomId] = [];
      }
      // Avoid duplicates
      const exists = $messages[roomId].some(m => m.id === message.id);
      if (!exists) {
        $messages[roomId].push(message);
        // Sort by timestamp
        $messages[roomId].sort((a, b) => a.timestamp - b.timestamp);
      }
      return $messages;
    });
  },

  // Set members for a room
  setMembersForRoom(roomId: string, members: RoomMember[]) {
    membersByRoom.update($members => {
      $members[roomId] = members;
      return $members;
    });
  },

  // Update sync state
  setSyncState(state: Partial<SyncState>) {
    syncState.update($state => ({ ...$state, ...state }));
  },
};
