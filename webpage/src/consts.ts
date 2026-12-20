export const SITE_TITLE = 'Sam Smith';
import gitIcon from "@/../public/github.svg";
import emialIcon from "@/../public/email.svg";
import linkedInIcon from "@/../public/linkedin.svg";
import resumeIcon from "@/../public/resume.svg";

export const PORTRAIT: { light: string; dark?: string } | undefined = {
  light: '/portrait-light.webp',
  dark: '/portrait-dark.webp',
};


export const LINKS = [
  { label: 'ssmith27@wooster.edu', copyText: 'ssmith27@wooster.edu', icon: emialIcon },
  { label: 'GitHub', href: 'https://github.com/samsmith00', icon: gitIcon },
  { label: "LinkedIn", href: 'https://www.linkedin.com/in/sam-smith-0550632a4/', icon: linkedInIcon },
  { label: "Resume", modal: true, icon: resumeIcon }
];
