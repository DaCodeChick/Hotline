// Matrix-related TypeScript types

export interface Room {
  id: string;
  name: string;
  topic?: string;
  avatar_url?: string;
  unread_count: number;
  last_message?: Message;
  is_direct: boolean;
  member_count: number;
}

export interface Message {
  id: string;
  room_id: string;
  sender: string;
  sender_display_name?: string;
  sender_avatar_url?: string;
  content: string;
  timestamp: number;
  event_type: string;
  is_edited: boolean;
}

export interface RoomMember {
  user_id: string;
  display_name?: string;
  avatar_url?: string;
  membership: "join" | "invite" | "leave" | "ban";
  power_level: number;
}

export interface UserProfile {
  user_id: string;
  display_name?: string;
  avatar_url?: string;
}

export interface LoginSession {
  user_id: string;
  access_token: string;
  homeserver: string;
  device_id: string;
}

export interface LoginResponse {
  user_id: string;
  access_token: string;
  homeserver: string;
  device_id: string;
}

export interface SyncState {
  is_syncing: boolean;
  last_sync: number | null;
  error?: string;
}
