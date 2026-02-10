<script lang="ts">
  import { screenSize } from "./lib/stores/screenSize";
  import { isLoggedIn } from "./lib/stores/matrix";
  import DesktopLayout from "./lib/components/layouts/DesktopLayout.svelte";
  import MobileLayout from "./lib/components/layouts/MobileLayout.svelte";
  import Login from "./lib/components/auth/Login.svelte";
  import RoomList from "./lib/components/chat/RoomList.svelte";
  import ChatView from "./lib/components/chat/ChatView.svelte";
</script>

{#if !$isLoggedIn}
  <!-- Show login screen when not authenticated -->
  <Login />
{:else}
  <!-- Show main app when authenticated -->
  {#if $screenSize === 'desktop' || $screenSize === 'tablet'}
    <DesktopLayout>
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
