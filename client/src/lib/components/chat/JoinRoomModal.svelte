<script lang="ts">
  import { invoke } from "@tauri-apps/api/core";
  import Modal from "../common/Modal.svelte";
  import { matrixStore } from "../../stores/matrix";
  import type { Room } from "../../types/matrix";

  export let isOpen = false;

  let roomIdOrAlias = "";
  let isLoading = false;
  let errorMessage = "";

  function handleClose() {
    isOpen = false;
    // Reset form
    roomIdOrAlias = "";
    errorMessage = "";
  }

  async function handleSubmit() {
    if (!roomIdOrAlias.trim()) {
      errorMessage = "Room ID or alias is required";
      return;
    }

    isLoading = true;
    errorMessage = "";

    try {
      const roomId = await invoke<string>("matrix_join_room", {
        roomIdOrAlias: roomIdOrAlias.trim(),
      });

      console.log(`[JoinRoom] Joined room: ${roomId}`);

      // Refresh rooms list
      const rooms = await invoke<Room[]>("matrix_get_rooms");
      matrixStore.setRooms(rooms);

      // Select the newly joined room
      matrixStore.selectRoom(roomId);

      // Close modal
      handleClose();
    } catch (error) {
      console.error("[JoinRoom] Failed:", error);
      errorMessage = `Failed to join room: ${error}`;
    } finally {
      isLoading = false;
    }
  }
</script>

<Modal {isOpen} title="Join Room" on:close={handleClose}>
  <form on:submit|preventDefault={handleSubmit} class="space-y-4">
    <!-- Info box -->
    <div class="p-3 bg-blue-900/30 border border-blue-700 rounded-lg text-blue-200 text-sm">
      <p class="font-semibold mb-1">How to join a room:</p>
      <ul class="list-disc list-inside space-y-1 text-xs">
        <li>Use room ID: <code class="bg-slate-800 px-1 rounded">!abc123:matrix.org</code></li>
        <li>Or room alias: <code class="bg-slate-800 px-1 rounded">#myroom:matrix.org</code></li>
      </ul>
    </div>

    <!-- Room ID/Alias Input -->
    <div>
      <label for="room-id" class="block text-sm font-medium text-slate-300 mb-2">
        Room ID or Alias <span class="text-red-500">*</span>
      </label>
      <input
        id="room-id"
        type="text"
        bind:value={roomIdOrAlias}
        placeholder="#general:matrix.org"
        class="w-full px-4 py-2 bg-slate-700 text-white border border-slate-600 rounded-lg focus:outline-none focus:ring-2 focus:ring-primary-500 font-mono text-sm"
        disabled={isLoading}
        required
      />
    </div>

    <!-- Error Message -->
    {#if errorMessage}
      <div class="p-3 bg-red-900/30 border border-red-700 rounded-lg text-red-300 text-sm">
        {errorMessage}
      </div>
    {/if}

    <!-- Actions -->
    <div class="flex justify-end space-x-3 pt-4">
      <button
        type="button"
        on:click={handleClose}
        class="px-4 py-2 text-slate-300 hover:text-white transition-colors"
        disabled={isLoading}
      >
        Cancel
      </button>
      <button
        type="submit"
        class="px-6 py-2 bg-primary-600 hover:bg-primary-700 text-white rounded-lg font-medium transition-colors disabled:opacity-50 disabled:cursor-not-allowed"
        disabled={isLoading || !roomIdOrAlias.trim()}
      >
        {isLoading ? "Joining..." : "Join Room"}
      </button>
    </div>
  </form>
</Modal>
