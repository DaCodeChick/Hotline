<script lang="ts">
  import { invoke } from "@tauri-apps/api/core";
  import Modal from "../common/Modal.svelte";
  import { matrixStore } from "../../stores/matrix";
  import type { Room } from "../../types/matrix";

  export let isOpen = false;

  let roomName = "";
  let roomTopic = "";
  let isPublic = false;
  let isLoading = false;
  let errorMessage = "";

  function handleClose() {
    isOpen = false;
    // Reset form
    roomName = "";
    roomTopic = "";
    isPublic = false;
    errorMessage = "";
  }

  async function handleSubmit() {
    if (!roomName.trim()) {
      errorMessage = "Room name is required";
      return;
    }

    isLoading = true;
    errorMessage = "";

    try {
      const roomId = await invoke<string>("matrix_create_room", {
        name: roomName.trim(),
        topic: roomTopic.trim() || undefined,
        isPublic,
      });

      console.log(`[CreateRoom] Created room: ${roomId}`);

      // Refresh rooms list
      const rooms = await invoke<Room[]>("matrix_get_rooms");
      matrixStore.setRooms(rooms);

      // Select the newly created room
      matrixStore.selectRoom(roomId);

      // Close modal
      handleClose();
    } catch (error) {
      console.error("[CreateRoom] Failed:", error);
      errorMessage = `Failed to create room: ${error}`;
    } finally {
      isLoading = false;
    }
  }
</script>

<Modal {isOpen} title="Create New Room" on:close={handleClose}>
  <form on:submit|preventDefault={handleSubmit} class="space-y-4">
    <!-- Room Name -->
    <div>
      <label for="room-name" class="block text-sm font-medium text-slate-300 mb-2">
        Room Name <span class="text-red-500">*</span>
      </label>
      <input
        id="room-name"
        type="text"
        bind:value={roomName}
        placeholder="My Awesome Room"
        class="w-full px-4 py-2 bg-slate-700 text-white border border-slate-600 rounded-lg focus:outline-none focus:ring-2 focus:ring-primary-500"
        disabled={isLoading}
        required
      />
    </div>

    <!-- Room Topic -->
    <div>
      <label for="room-topic" class="block text-sm font-medium text-slate-300 mb-2">
        Topic (optional)
      </label>
      <input
        id="room-topic"
        type="text"
        bind:value={roomTopic}
        placeholder="What's this room about?"
        class="w-full px-4 py-2 bg-slate-700 text-white border border-slate-600 rounded-lg focus:outline-none focus:ring-2 focus:ring-primary-500"
        disabled={isLoading}
      />
    </div>

    <!-- Public/Private Toggle -->
    <div class="flex items-center space-x-3">
      <input
        id="is-public"
        type="checkbox"
        bind:checked={isPublic}
        class="w-4 h-4 text-primary-600 bg-slate-700 border-slate-600 rounded focus:ring-primary-500"
        disabled={isLoading}
      />
      <label for="is-public" class="text-sm text-slate-300">
        Make this room public (anyone can find and join)
      </label>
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
        disabled={isLoading || !roomName.trim()}
      >
        {isLoading ? "Creating..." : "Create Room"}
      </button>
    </div>
  </form>
</Modal>
