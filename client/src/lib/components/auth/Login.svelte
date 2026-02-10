<script lang="ts">
  import { invoke } from '@tauri-apps/api/core';
  import { matrixStore } from '../../stores/matrix';
  import type { LoginResponse } from '../../types/matrix';

  let homeserver = 'https://matrix.org';
  let username = '';
  let password = '';
  let isLoading = false;
  let error = '';

  async function handleLogin() {
    if (!homeserver || !username || !password) {
      error = 'Please fill in all fields';
      return;
    }

    try {
      isLoading = true;
      error = '';
      
      const response = await invoke<LoginResponse>('matrix_login', {
        homeserver,
        username,
        password,
      });
      
      // Store session data
      matrixStore.setSession(response);
      
      // Start syncing
      await invoke('matrix_sync');
      
      // Load rooms
      await loadRooms();
      
    } catch (err) {
      error = String(err);
      console.error('Login failed:', err);
    } finally {
      isLoading = false;
    }
  }

  async function loadRooms() {
    try {
      const rooms = await invoke('matrix_get_rooms');
      matrixStore.setRooms(rooms as any[]);
    } catch (err) {
      console.error('Failed to load rooms:', err);
    }
  }

  function handleKeyPress(event: KeyboardEvent) {
    if (event.key === 'Enter') {
      handleLogin();
    }
  }
</script>

<div class="login-container h-full flex items-center justify-center bg-slate-900">
  <div class="login-form max-w-md w-full mx-4">
    <div class="text-center mb-8">
      <h1 class="text-4xl font-bold mb-3 bg-gradient-to-r from-blue-400 to-purple-500 bg-clip-text text-transparent">
        Hotline Connect 2.0
      </h1>
      <p class="text-slate-400">
        Privacy-first decentralized communication
      </p>
    </div>

    <div class="bg-slate-800 backdrop-blur rounded-lg p-6 shadow-xl">
      <h2 class="text-xl font-semibold mb-6">Sign in to Matrix</h2>
      
      {#if error}
        <div class="bg-red-900/50 border border-red-700 text-red-200 px-4 py-3 rounded-lg mb-4">
          {error}
        </div>
      {/if}

      <div class="space-y-4">
        <div>
          <label class="block text-sm font-medium mb-2">Homeserver URL</label>
          <input
            type="text"
            class="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
            placeholder="https://matrix.org"
            bind:value={homeserver}
            on:keypress={handleKeyPress}
            disabled={isLoading}
          />
        </div>

        <div>
          <label class="block text-sm font-medium mb-2">Username</label>
          <input
            type="text"
            class="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
            placeholder="@username:matrix.org"
            bind:value={username}
            on:keypress={handleKeyPress}
            disabled={isLoading}
          />
        </div>

        <div>
          <label class="block text-sm font-medium mb-2">Password</label>
          <input
            type="password"
            class="w-full px-4 py-2 bg-slate-700 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
            placeholder="Enter password"
            bind:value={password}
            on:keypress={handleKeyPress}
            disabled={isLoading}
          />
        </div>

        <button
          class="w-full px-4 py-2 bg-blue-600 hover:bg-blue-700 rounded-lg font-semibold transition disabled:opacity-50 disabled:cursor-not-allowed"
          on:click={handleLogin}
          disabled={isLoading}
        >
          {isLoading ? 'Signing in...' : 'Sign In'}
        </button>
      </div>

      <div class="mt-6 text-center text-sm text-slate-400">
        <p>Don't have an account? <a href="https://app.element.io/#/register" target="_blank" class="text-blue-400 hover:underline">Register on Element</a></p>
      </div>
    </div>
  </div>
</div>
