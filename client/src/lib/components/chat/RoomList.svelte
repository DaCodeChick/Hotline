<script lang="ts">
  import { rooms, currentRoomId, matrixStore, isDemoMode } from '../../stores/matrix';
  import type { Room } from '../../types/matrix';
  import CreateRoomModal from './CreateRoomModal.svelte';
  import JoinRoomModal from './JoinRoomModal.svelte';

  let showCreateModal = false;
  let showJoinModal = false;

  function selectRoom(room: Room) {
    matrixStore.selectRoom(room.id);
  }

  function getRoomDisplayName(room: Room): string {
    if (room.name) return room.name;
    if (room.is_direct) return 'Direct Message';
    return room.id;
  }

  function formatMemberCount(count: number): string {
    if (count === 0) return '';
    if (count === 1) return '1 member';
    return `${count} members`;
  }

  function handleCreateRoom() {
    if ($isDemoMode) {
      alert('Create room is not available in demo mode. Please log in with a Matrix account.');
      return;
    }
    showCreateModal = true;
  }

  function handleJoinRoom() {
    if ($isDemoMode) {
      alert('Join room is not available in demo mode. Please log in with a Matrix account.');
      return;
    }
    showJoinModal = true;
  }
</script>

<div class="room-list h-full flex flex-col bg-slate-900">
  <!-- Header -->
  <div class="px-4 py-3 border-b border-slate-700">
    <h2 class="text-lg font-semibold">Rooms</h2>
  </div>

  <!-- Room list -->
  <div class="flex-1 overflow-y-auto">
    {#if $rooms.length === 0}
      <div class="p-4 text-center text-slate-400">
        <p>No rooms yet</p>
        <p class="text-sm mt-2">Create or join a room to get started</p>
      </div>
    {:else}
      {#each $rooms as room (room.id)}
        <button
          class="w-full px-4 py-3 text-left hover:bg-slate-800 transition-colors border-b border-slate-800 {room.id === $currentRoomId ? 'bg-slate-800' : ''}"
          on:click={() => selectRoom(room)}
        >
          <div class="flex items-start justify-between">
            <div class="flex-1 min-w-0">
              <div class="flex items-center gap-2">
                <span class="font-semibold truncate">{getRoomDisplayName(room)}</span>
                {#if room.unread_count > 0}
                  <span class="bg-blue-600 text-xs px-2 py-0.5 rounded-full">
                    {room.unread_count}
                  </span>
                {/if}
              </div>
              
              {#if room.topic}
                <p class="text-sm text-slate-400 truncate mt-1">{room.topic}</p>
              {/if}
              
              {#if room.member_count > 0}
                <p class="text-xs text-slate-500 mt-1">
                  {formatMemberCount(room.member_count)}
                </p>
              {/if}
            </div>
          </div>
        </button>
      {/each}
    {/if}
  </div>

  <!-- Actions -->
  <div class="p-3 border-t border-slate-700 space-y-2">
    <button 
      on:click={handleCreateRoom}
      class="w-full px-4 py-2 bg-blue-600 hover:bg-blue-700 rounded-lg font-semibold transition"
    >
      Create Room
    </button>
    <button 
      on:click={handleJoinRoom}
      class="w-full px-4 py-2 bg-slate-700 hover:bg-slate-600 rounded-lg font-semibold transition"
    >
      Join Room
    </button>
  </div>
</div>

<!-- Modals -->
<CreateRoomModal bind:isOpen={showCreateModal} />
<JoinRoomModal bind:isOpen={showJoinModal} />

<style>
  .room-list {
    /* Ensure proper scrolling */
    min-height: 0;
  }
</style>
