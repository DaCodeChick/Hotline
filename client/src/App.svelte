<script lang="ts">
  import { onDestroy } from "svelte";
  import { screenSize } from "./lib/stores/screenSize";
  import { isLoggedIn, isDemoMode } from "./lib/stores/matrix";
  import { startSync, stopSync } from "./lib/services/sync";
  import DesktopLayout from "./lib/components/layouts/DesktopLayout.svelte";
  import MobileLayout from "./lib/components/layouts/MobileLayout.svelte";
  import Login from "./lib/components/auth/Login.svelte";
  import RoomList from "./lib/components/chat/RoomList.svelte";
  import ChatView from "./lib/components/chat/ChatView.svelte";

  // Start sync when logged in, stop when logged out
  $: if ($isLoggedIn && !$isDemoMode) {
    startSync();
  } else {
    stopSync();
  }

  // Clean up on component destroy
  onDestroy(() => {
    stopSync();
  });
</script>

{#if !$isLoggedIn}
  <!-- Show login screen when not authenticated -->
  <Login />
{:else}
  <!-- Show main app when authenticated -->
  {#if $screenSize === 'desktop' || $screenSize === 'tablet'}
    <DesktopLayout>
      <!-- Demo mode indicator -->
      {#if $isDemoMode}
        <div class="absolute top-2 right-2 bg-purple-600 text-white px-3 py-1 rounded-full text-xs font-semibold z-50 shadow-lg">
          🎮 DEMO MODE
        </div>
      {/if}
      
      <!-- Desktop layout: Room list on left, chat view on right -->
      <div class="flex h-full">
        <!-- Room list sidebar -->
        <div class="w-80 border-r border-slate-700">
          <RoomList />
        </div>
        
        <!-- Chat view -->
        <div class="flex-1">
          <ChatView />
        </div>
      </div>
    </DesktopLayout>
  {:else}
    <MobileLayout>
      <!-- Mobile layout: TODO - Add mobile-specific navigation -->
      <div class="h-full">
        <RoomList />
      </div>
    </MobileLayout>
  {/if}
{/if}

<style>
  :global(body) {
    margin: 0;
    padding: 0;
    overflow: hidden;
  }
</style>
