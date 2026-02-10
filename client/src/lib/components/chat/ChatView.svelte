<script lang="ts">
  import { currentRoom, currentRoomMessages, matrixStore, isDemoMode } from '../../stores/matrix';
  import { invoke } from '@tauri-apps/api/core';
  
  let messageInput = '';
  let messagesContainer: HTMLDivElement;
  let sendingMessage = false;

  async function sendMessage() {
    if (!messageInput.trim() || !$currentRoom || sendingMessage) return;
    
    try {
      sendingMessage = true;
      
      if ($isDemoMode) {
        // Demo mode: Add message locally
        const demoMessage = {
          id: `$demo${Date.now()}`,
          room_id: $currentRoom.id,
          sender: '@demo:hotline.local',
          sender_display_name: 'You',
          sender_avatar_url: undefined,
          content: messageInput.trim(),
          timestamp: Date.now() / 1000,
          event_type: 'm.room.message',
          is_edited: false,
        };
        
        matrixStore.addMessage($currentRoom.id, demoMessage);
      } else {
        // Real mode: Send via Matrix
        await invoke('matrix_send_message', {
          roomId: $currentRoom.id,
          message: messageInput.trim(),
        });
      }
      
      messageInput = '';
      
      // Scroll to bottom after sending
      setTimeout(() => scrollToBottom(), 100);
    } catch (error) {
      console.error('Failed to send message:', error);
      alert(`Failed to send message: ${error}`);
    } finally {
      sendingMessage = false;
    }
  }

  function handleKeyPress(event: KeyboardEvent) {
    if (event.key === 'Enter' && !event.shiftKey) {
      event.preventDefault();
      sendMessage();
    }
  }

  function scrollToBottom() {
    if (messagesContainer) {
      messagesContainer.scrollTop = messagesContainer.scrollHeight;
    }
  }

  function formatTimestamp(timestamp: number): string {
    const date = new Date(timestamp * 1000);
    const now = new Date();
    const isToday = date.toDateString() === now.toDateString();
    
    if (isToday) {
      return date.toLocaleTimeString([], { hour: '2-digit', minute: '2-digit' });
    } else {
      return date.toLocaleDateString([], { month: 'short', day: 'numeric' }) + ' ' +
             date.toLocaleTimeString([], { hour: '2-digit', minute: '2-digit' });
    }
  }

  // Scroll to bottom when messages change
  $: if ($currentRoomMessages) {
    setTimeout(() => scrollToBottom(), 100);
  }
</script>

<div class="chat-view h-full flex flex-col bg-slate-800">
  {#if $currentRoom}
    <!-- Chat header -->
    <div class="px-6 py-4 border-b border-slate-700">
      <h2 class="text-xl font-semibold"># {$currentRoom.name || $currentRoom.id}</h2>
      {#if $currentRoom.topic}
        <p class="text-sm text-slate-400 mt-1">{$currentRoom.topic}</p>
      {/if}
      {#if $currentRoom.member_count > 0}
        <p class="text-xs text-slate-500 mt-1">
          {$currentRoom.member_count} {$currentRoom.member_count === 1 ? 'member' : 'members'}
        </p>
      {/if}
    </div>

    <!-- Messages area -->
    <div 
      bind:this={messagesContainer}
      class="flex-1 overflow-y-auto p-6 space-y-4"
    >
      {#if $currentRoomMessages.length === 0}
        <div class="text-center text-slate-400 mt-8">
          <p>No messages yet</p>
          <p class="text-sm mt-2">Be the first to send a message!</p>
        </div>
      {:else}
        {#each $currentRoomMessages as message (message.id)}
          <div class="message">
            <div class="flex items-start gap-3">
              <!-- Avatar placeholder -->
              <div class="w-10 h-10 rounded-full bg-slate-700 flex items-center justify-center flex-shrink-0">
                <span class="text-sm font-semibold">
                  {(message.sender_display_name || message.sender)[0].toUpperCase()}
                </span>
              </div>
              
              <!-- Message content -->
              <div class="flex-1 min-w-0">
                <div class="flex items-baseline gap-2">
                  <span class="font-semibold">
                    {message.sender_display_name || message.sender}
                  </span>
                  <span class="text-xs text-slate-500">
                    {formatTimestamp(message.timestamp)}
                  </span>
                </div>
                <p class="text-slate-200 mt-1 break-words whitespace-pre-wrap">
                  {message.content}
                </p>
              </div>
            </div>
          </div>
        {/each}
      {/if}
    </div>

    <!-- Message input -->
    <div class="px-6 py-4 border-t border-slate-700">
      <div class="flex gap-3">
        <input
          class="flex-1 px-4 py-2 bg-slate-900 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
          placeholder="Type a message..."
          bind:value={messageInput}
          on:keypress={handleKeyPress}
          disabled={sendingMessage}
        />
        <button 
          class="px-6 py-2 bg-blue-600 hover:bg-blue-700 rounded-lg font-semibold transition disabled:opacity-50 disabled:cursor-not-allowed"
          on:click={sendMessage}
          disabled={!messageInput.trim() || sendingMessage}
        >
          {sendingMessage ? 'Sending...' : 'Send'}
        </button>
      </div>
    </div>
  {:else}
    <!-- No room selected -->
    <div class="flex-1 flex items-center justify-center text-slate-400">
      <div class="text-center">
        <p class="text-xl mb-2">Select a room to start chatting</p>
        <p class="text-sm">Choose from the room list on the left</p>
      </div>
    </div>
  {/if}
</div>

<style>
  .chat-view {
    min-height: 0;
  }
</style>
