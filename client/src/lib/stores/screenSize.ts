import { writable, derived } from 'svelte/store';

export type ScreenSize = 'mobile' | 'tablet' | 'desktop';

export const breakpoints = {
  mobile: 640,   // 0-640px    (phones)
  tablet: 1024,  // 641-1024px (tablets)  
  desktop: 1024, // 1025px+    (desktop)
} as const;

// Create a writable store for window width
export const windowWidth = writable(
  typeof window !== 'undefined' ? window.innerWidth : 1920
);

// Derive screen size from window width
export const screenSize = derived<typeof windowWidth, ScreenSize>(
  windowWidth,
  ($width) => {
    if ($width <= breakpoints.mobile) return 'mobile';
    if ($width <= breakpoints.tablet) return 'tablet';
    return 'desktop';
  }
);

// Convenience derived stores
export const isMobile = derived(screenSize, ($size) => $size === 'mobile');
export const isTablet = derived(screenSize, ($size) => $size === 'tablet');
export const isDesktop = derived(screenSize, ($size) => $size === 'desktop');

// Initialize window resize listener
if (typeof window !== 'undefined') {
  const updateWidth = () => windowWidth.set(window.innerWidth);
  window.addEventListener('resize', updateWidth);
  
  // Clean up on module unload (for HMR)
  if (import.meta.hot) {
    import.meta.hot.dispose(() => {
      window.removeEventListener('resize', updateWidth);
    });
  }
}
